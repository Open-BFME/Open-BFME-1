# ControlBar scheme setters 0x0049F8B0 / 0x0049FC90: exact through a file-static selection cache (2026-12-14)

**Landed in game/GameEngine/Source/GameClient/GUI/ControlBar/ControlBar.cpp (75/75 rows).**
- `setControlBarSchemeByPlayer` (790 B): the bank was 61 diffs.
- `setControlBarSchemeByPlayerTemplate` (818 B): the bank was 6 diffs.
- `switchToContext` 0x0049E780 stays exact.
- The two naked lift units are removed.

**Shared delta.** Every inlined copy of `switchToContext` had the selection-cache store and
the chat-global load in the opposite order from retail. Two changes together fix it:
- The cache at 0x012F340C becomes `static Drawable *g_Rva012F340C;` (it was
  `extern volatile`). All 10 retail `.text` references to 0x012F340C are this TU's
  switchToContext copies: two each in 0x0049E780, 0x0049F8B0 and 0x0049FC90, and four in
  0x004A2500. This is the docs/shape_levers.md lever "A datum that is file-static in retail
  cannot stay a data row".
- The source stores the cache first, in natural order:
  `cache = current; current = draw; if (chat == 0 && ...)`.

**Observed effect.** With internal linkage, VC7.1 sinks the early cache store below the chat
load when the old pointer and the chat pointer are in different registers, as in retail. With
an extern datum the store never moves. evaluateContextUI 0x004A2500 is not fixed by this: its
old pointer shares EAX with chat in retail, and its separate residue is in
attempt_support/20261214-004a2500-evaluatecontextui-home-tu.md.

**Records.** The external name `?g_Rva012F340C@@3PCVDrawable@@C` is no longer emitted. Its
symbols.csv pin and dir32 record remain until a sanctioned retire path exists:
`dir32_record.py retire` needs a new ledger-owned name, and a file-static has none.

**Name-check false pairs.**
- `TheGameLogic` -> `BFME_CONTEXT_GAME_LOGIC`: the setters read GameLogic through the
  existing view macro `((BfmeContextSwitchGameLogicView *)TheGameLogic)`. TheGameLogic is
  not renamed and is still used.
- `Player` -> `BfmeSourceCB` and `setControlBarSchemeByPlayer` -> `bfmeTake`: both right-hand
  tokens already exist in ControlBar.cpp at HEAD (4 and 2 uses). The checker aligned them
  against tokens of the deleted lift file. Player and setControlBarSchemeByPlayer are not
  renamed.
