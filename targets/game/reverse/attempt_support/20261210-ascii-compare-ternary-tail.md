# AsciiString::compare out-of-line copy: the ternary-tail lever and why it is blocked

BFME 1 input: 96b22127e7 (the sources are unchanged from b9282ca34b). The
compiler is MSVC 7.1 with each TU's own `// cl:` flags. This note continues
`20261111-ascii-compare-ownership.md`, which established that 0x0005FEB0 is
`?compare@?$StringBase@D@@QBEHABV1@@Z` and that the AsciiString name has no
retail body of its own.

## The blocker

`link_check.py next --family strings` ranks
`#1 12,617 B losers ?compare@AsciiString@@QBEHABV1@@Z`. The census judges every
COMDAT copy of that name against retail through the pinned ILT stub 0x000220C5,
which jumps to 0x0005FEB0.

`build/scratch/defscan.py` (not tracked) hashes each copy in `build/match` with
relocations masked. Before the edit:

| Copies | Name | Size | Spelling | Census verdict |
|---|---|---|---|---|
| 85 | AsciiString | 92 B | early return | wrong |
| 2 | `StringBase<char>` | 92 B | early return | wrong |
| 82 | AsciiString | 5 B | `jmp` forwarder | retail (via the stub) |
| 9 | AsciiString | 89 B | Zero Hour `strcmp` body | wrong |
| 50 | `StringBase<char>` | 92 B | | retail |

## Observation: the tail spelling decides the out-of-line copy

- Retail 0x0005FEB0 ends `sub edx,ebx; mov eax,edx`.
- The early return, `if (c != 0) return c; return thisLen - thatLen;`, compiles
  the out-of-line copy to `mov eax,edx; sub eax,ebx`: the same size, but
  different bytes.
- `return c ? c : thisLen - thatLen;` compiles it to retail. The matched
  `template<> inline StringBase<char>::compare` specializations already use this
  spelling.
- Measured in `AsciiStringHashErase000D6560.cpp`: the row stays EXACT, and
  `probe.py ... '?compare@AsciiString@@QBEHABV1@@Z' 0x0005FEB0` is EXACT.

## What the full gate showed

The patch `20261210-ascii-compare-ternary-tail.patch` applies the ternary to five
headers:

- WWLib `ascii_string.h`;
- the `asciistring_downloadmanager`, `campaignmanagerascii`, `gameclientxfer`
  and `stringbaseascii` shims.

With the patch, all 96 TUs that emitted a wrong copy pass (1,240 rows), and
every 92 B copy becomes retail. The header still reaches 3,107 TUs, so the full
gate ran (this needs 659f74114e on Windows). It failed 68 of 173,472 rows:

- **Two real rows broke**, both through WWLib `ascii_string.h`:
  - `?init@ScriptEngine@@UAEXXZ` (0x003107F0, 57,072 B) at +0x1FF: retail has
    `mov ecx,4; mov ebx,3`, ours has `mov eax,4; xor ecx,ecx; mov ebx,3`;
  - `?startNewGame@GameLogic@@QAEX_N@Z` (0x00394260) at +0x131B: the
    `mov ebx/mov edi` stack loads are swapped.

  Neither is fixable by repinning. The inline spelling changes register
  allocation inside these large callers.
- **About 60 rows were EH funclets with renumbered `$L` labels.**
  - `eh_state_pins.py --fix` repins the `asciistring_downloadmanager` and
    `stringbaseascii` cases as twin-proven.
  - Under `campaignmanagerascii`, five rows in `Bfme5PositiveAsciiMapCleanup`
    and `Bfme5EvaSideSoundsCleanup` report "unprovable unanchored".
- **Without `ascii_string.h` and `campaignmanagerascii`,** the remaining
  shims and in-file edits make only about 20 of about 130 copies retail.
  `ascii_string.h` alone supplies more than 100 of the wrong copies. This was
  not worth landing.

## Hypotheses

- **Ruled out:**
  - the early return (the current tree);
  - the ternary everywhere (breaks `ScriptEngine::init` and `startNewGame`);
  - the inline `StringBase` forwarder (b9282ca34b).

    The forwarder is retail as a 5 B stub, but most consumers need the inline
    `repe cmpsb` body. Only 28 TUs are compatible.
- **Open:** one retail source produced both the inlined sites and the 92 B
  copy, so a third spelling should satisfy `ScriptEngine::init`, `startNewGame`
  and the out-of-line copy together. Possible variations:
  - the declaration order of the four locals;
  - computing `n` inside the `memcmp` argument;
  - `int result` declared without `const`, as `StringBase.cpp` does.

  Test each candidate against those two rows and `AsciiStringHashErase000D6560`
  before running a gate.
- **Alternative:** the banked imported-forceinline policy from 20261111, which
  suppresses the unused copies instead of reshaping them.

The nine 89 B copies come from the Zero Hour `AsciiString.h` `strcmp` body
(`Player`, `Chat`, `WOLLoginMenu`, `ScoreScreen`, `ThingTemplate` and four
`Archived*Map*` units). They are a separate problem.

## Resume

1. `git apply` the patch.
2. `./build.sh script_engine.cpp GameLogicLoadAllObjects0038F7B0.cpp AsciiStringHashErase000D6560.cpp`.
3. Iterate on the spelling in `ascii_string.h` only; the shims follow once it
   works.
