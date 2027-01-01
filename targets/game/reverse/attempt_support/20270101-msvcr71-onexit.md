# Keep the BFME1 CRT exit wrapper and import its DLL pointer

## Evidence

Open-BFME-2 at `e2e99959950e6eebfe1ced5663aa05de320afc52` uses
`defined_externals` and `make_import_libs` in `tools/link_cycle.py` to request
DATA imports for names with source definitions. Its recovery commit
`cb0dc8492fdd6f138e041e2aa710c59cad726155` records the source, native COFF
comparison and focused link in `reverse/attempt_support/0x006291d2-crt-onexit/`.
The recorded hash matches that revision of
`Code/Libraries/Source/WWVegas/WWDebug/AtexitThunk.cpp`. Commit
`0a536225be709f2e31a29cc83558c1f850378cf1` replaced declarations with
`stdlib.h`. No corresponding implementation was found in BFME2-Rebuild
at `d4b755ce67119375ac0f7d1961fd510738682628`.

BFME1 has its own [native member evidence](../identity_evidence/20261120-fp8-atonexit-members.md).
The matched C implementation in `game/Libraries/Source/WWVegas/WWDebug/AtexitThunk.c`
owns the 38-byte wrapper at RVA `0x009F6E00`, its 18-byte adapter and two
independent four-byte COMMONs. BFME2's C++ storage layout does not transfer.
The BFME1 object's wrapper bytes and five named relocations match the shipped
MSVC 7.1 `atonexit.obj`. A generated CODE import for `MSVCR71.dll!_onexit`
provides a second callable `__onexit` and causes LNK2005.

## Adaptation

Keep the existing six-byte thunk checks. For the wrapper, require one real
matched owner, its full code extent and all five zero-addend COFF relocations.
Check the three table references against the owner's matched data rows.
Check the conditional jump through `_onexit` and the direct call through the
`__dllonexit` thunk against the respective slots in the retail PE. Reject
competing definitions and a source-provided IAT cell. Only then request
`_onexit DATA` in the generated import library so it supplies `__imp___onexit`.
The shipped archives, game sources, ledgers and closure rules stay unchanged.

## Verification

At BFME1 `368794000beee2b1f3d5c6de3cbbab3323b0f9be` the scoped build passed
both functions, both data rows and four DIR32 references.
`tools/tests/test_link_cycle_runtime.py` reproduces the duplicate with a CODE
import. The corrected focused DLL links without force at both image bases.
The test checks the selected object, both DLL imports, the adapter call and
the table operands in the linked images. Negative controls cover unproved
owners, competing objects, missing relocations, altered code and wrong slots.
The fixture does not execute the game or award recovery credit.

The separate no-force comparison reused 22,498 objects from BFME1
`9fc99af2c97c711782eb6ba11c70acc2b666fb1b` in the same order, with
`/NODEFAULTLIB`, 13 generated import libraries and the shipped `msvcrt.lib`
and `oldnames.lib`. Object hashes matched before and after the link. The
only definition change was `_onexit DATA`. Rechecking the final guards
reproduced the same import archives apart from archive and COFF timestamps.
LNK2005 fell from 1,514 to 1,513. Only the duplicate for `__onexit` and
its LNK4006 warning disappeared. Both runs ended at LNK1120 with 79,094
unresolved names and 82,478 unresolved diagnostics. This comparison uses
the recorded inputs and does not measure newer game revisions.

The focused gate, linker, census and import-ownership suites passed 189
tests on rerun with one empty optional red-team fixture skipped. One
earlier run of the existing spliced-assembly test differed at COFF timestamp
byte 4. The broader suite passed 226 tests with one skip and seven failures
in the identity and currency tests. All seven reproduced against unmodified
`368794000b` tools on Windows with Python 3.13. The snapshot check reported
different file generations for the installed Python DLL, and the dirty-tree
test failed to decode an empty subprocess response. No check was relaxed.
