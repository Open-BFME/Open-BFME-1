# 0x008C4310 is AptCIH::Remove

Target: retail 1.03 unpacked `lotrbfme.exe`, RVA `0x008C4310`, 111 bytes,
`__thiscall`, no stack arguments. The row was `BfmeObj4310::bfmeDrop`.

## The class is AptCIH (BFME 1 evidence)

The body calls `0x008C3F10` on its own `this` with argument 1. `0x008C3F10` is
`AptCIH::ClearCIH`; its class is established from BFME 1's `AptCIH.h` asserts in
`008c3f10-aptcih-clearcih.md`. A member function passing `this` unchanged to an
`AptCIH` member is itself operating on an `AptCIH`. `BfmeObj4310` was a second
private view of that class: its only other declared member, `bfmeCleanup(int)`,
was an `/alternatename` alias onto the same `0x008C3F10`.

A second view in `AptLoad.cpp` carried an inline test that the type code is in
12..19 with the defined bit set. That is the range of the instance types
`AptCIH.h` asserts (12 `isShapeInst` .. 18 `isAnimationInst`), and EA's asserts
call the test `isCIH()`.

## The method is Remove

- `targets/game/reverse/ea_evidence.csv` labels `0x008C4310` `AptCIH::Remove`
  (route `chain`, basis `aligned`), from the paired BFME 2 WorldBuilder function
  in `Apt\AptCIH.cpp`.
- The body's work fits: it drops `this` from the tracker list, clears the
  pool's current-instance slot if it is `this`, calls `ClearCIH(1)`, unlinks
  the node when its packed count exceeds 1, and releases.

As with `ClearCIH`, the label alone was `aligned`; the class identity is
independent of it.

## Consequences in this change

- `BfmeTracker4310::bfmeDrop` (`0x00896FF0`) takes the class by pointer, so its
  decorated name changes with the class name. Its own name is unchanged.
- Callers that reached `ClearCIH` through the `int`-parameter alias now call
  `ClearCIH(char)` directly. Retail pushes a byte-sized immediate either way.

Not established: the member names and layout of `AptCIH`.
