# Name pairs in MainMenuUtils.cpp that are not renames

The online start at 0x0062EA60 and its two message box callbacks moved into
MainMenuUtils.cpp, the unit of the variables they share. That unit held
unmatched Zero Hour copies of the same three functions, which the recovered
bodies replace. No recorded symbol changes its name because of this.

- `?Rva0062EA60StartOnline@@YAXXZ` keeps its ledger name. The unmatched copy was
  called `startOnline`, so the checker pairs `startOnline`, and
  `HandleCanceledDownload` next to a call of it, with the ledger name. The Zero
  Hour name can still be proposed through `tools/name_lane.py`.
- `startOnline` -> `_bfme_showOnlineShell`: a call in the removed callback is
  paired with the new call to 0x0055C180. BFME opens that shell when
  `showOnlineShellFlag` is set, and Zero Hour's login window otherwise.
- `GameWindow` -> `BfmeAptScreenMainMenu`: the old unit declared `GameWindow`
  itself, MainMenuUtils.cpp takes it from its headers. Both units already
  declared `BfmeAptScreenMainMenu`.
- `slot08`, `slot10`, `slot14`: numbered table slots of the removed unit's
  private views, paired with the declaration of the online start.
