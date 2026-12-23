# RefHandle008958D0 destructor COMDAT (link queue #22)

## Symptom

`??1RefHandle008958D0@@QAE@XZ` (35 bytes at 0x00784A70, row in
`game/GameEngine/Source/Common/Rva00784A70Cleanup.cpp`) loses in the
census: `game/Libraries/Source/Apt/Rva00893030ManagerFind.cpp` and
`game/Libraries/Source/Apt/Rva00895A00CreateHandle.cpp` each emit a
32-byte `dec`/`TheBfmeFree` copy, judged wrong against the retail
35-byte accessor body (calls `?decrement@Rva00894D90Accessor@@SAIPAI@Z`
and `?bfmeDropA@@YAXPAX@Z`, with a reload of `m_object` after the first
call).

## Evidence

The parents `rva00895950` (163 B) and `rva00895A00` (274 B) are
byte-verified with the `dec`/`free` form inlined at their cleanup sites
(retail tail `ff 0e; jne; call ??1BfmeDropObjectA; push 0x18; call
TheBfmeFree`). The EH funclets `dup_00C570B8`/`dup_00C570E8` call the
standalone destructor through ILT 0x000463AD.

## Variants tried (all reverted; both TUs back to the verified state)

- Accessor spelling, accessors declared-only: COMDAT becomes exactly
  retail (35 B, hash d8d0fae12a69), but the parents inline the accessor
  calls and break at the cleanup site only.
- Accessors defined inline (`__forceinline`/`static`/`noinline`):
  parents match, COMDAT folds to 34 B (hash 28897ac9fc81, wrong).
- `__declspec(dllimport) __forceinline` on the in-class dtor: the EH
  funclet changes to an `__imp_` call; the dup row loses its anchor.
- `__declspec(noinline)` / declare-only dtor: parent frame shifts.
- In-class `dec`/`free` plus out-of-line accessor definition: C2264,
  the in-class definition wins.
- Explicit fall-through destroy in `rva00895950`: whole parent
  restructures.

## Resume condition

A spelling that inlines `dec`/`free` into the parents but keeps the
accessor calls in the standalone COMDAT (the `Rva00784A70Cleanup.cpp`
comment already notes the Apt TUs "inline the drop into their copies").
Nothing in the tree changed since these trials; do not repeat them
unchanged. Claim 0xF2AD7658 was released unlanded.
