# 0x0089E2B0: the Apt string's replace-all keeps its address-derived name

The bank draft `targets/game/reverse/attempts/0x0089e2b0.cpp` called the body
`?Replace@EAStringC@@QAEHPBD0@Z`. The landed row is
`?rva0089E2B0@EAStringC@@QAEHPBD0@Z`.

- What it is: counts the matches of the first string, reserves the new length
  once, copies the pieces and the replacements over and returns the count.
- The name: `Replace` describes the behaviour, and nothing in the image or in the
  reference sources gives the member that name.
  `python3 tools/ilt_oracle.py check '?Replace@EAStringC@@QAEHPBD0@Z' 0x0089E2B0`
  answers UNTESTABLE: the body is called directly, not through a thunk.
- `symbols.csv` already pinned the body as `rva0089E2B0` with "original identity
  unknown", seen from its caller 0x0089EFE0. The method keeps that member name.
  Its class is the string class of the constructor 0x0089DFD0 that it calls.
