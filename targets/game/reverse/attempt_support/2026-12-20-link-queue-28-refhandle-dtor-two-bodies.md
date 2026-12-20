# Link queue #28: ??1RefHandle008958D0@@QAE@XZ, two byte-distinct retail bodies

Census bf1a878182. Six COMDAT emitters, two digests:

- `3e30e419f464` (retail): Common/Rva00784A70Cleanup.cpp (kept, first in link order), Apt/AptReleaseUnreferenced00893820.cpp, Apt/BfmeFixup008A2580.cpp.
- `55035f91093c` (wrong): Apt/Rva00893030ManagerFind.cpp, Apt/Rva00895A00CreateHandle.cpp, Apt/Rva00895D30ManagerSubmit.cpp.

The link already keeps retail's body; the queue charges the three wrong copies as `losers` (keep_rule `retail`: a copy proven wrong always loses).

Why they differ: retail's out-of-line destructor 0x00784A70 (35 B) calls `Rva00894D90Accessor::decrement` (0x00894D90, `--*v`) and `bfmeDropA` (0x00895320, `~BfmeDropObjectA` + `TheBfmeFree(p, 0x18)`) out of line. The matched Apt parents (`rva00895950` 0x00895950 +0x77..+0x8B, `rva00895A00`) inline both helpers into the main-path destruction: `dec [esi]; jne; call ??1BfmeDropObjectA; push 18h; push esi; call [TheBfmeFree]`. Those TUs therefore emit the same inline destructor, with helpers inlined, as their select-any copy. Their unwind funclets (0x00C570B8, 0x00C570E8) call the destructor through ILT 0x000463AD, so the TUs must emit the name.

So retail's own Apt objects carried a byte-distinct copy that lost to 0x00784A70 at link time. This is the "COMDAT name retail shipped in two byte-distinct bodies" wall in docs/shape_levers.md (isHosting), except that here only one body has a retail address.

Not tried, assessed:

- Making the Apt destructor the retail form (out-of-line helper calls) changes the inlined main-path bytes of every Apt parent.
- Renaming the Apt view (`#define RefHandle008958D0 ...`) changes the mangled names of the matched parents, which return `RefHandle008958D0`.
- `#pragma inline_depth(0)` around the Apt destructor so only its COMDAT keeps the calls: needs inline definitions of `decrement`/`bfmeDropA` in the Apt TUs, which already have owners (risk of duplicates), and MSVC 7.1 inline_depth scoping is not measured.

Unblock options: a ledger/policy rule that a `wrong` copy does not lose when the kept copy is `retail` and the copy is the same source with helpers inlined (owner decision), or a measured inline_depth experiment.
