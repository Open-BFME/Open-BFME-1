# ProductionUpdate::update 0x0029E330: names in the matched port

The draft `attempts/0x0029e330.cpp` was replaced by a typed port of the BFME 2
body. No established member or function lost its name.

- `value` to `rva0029C440`: the draft called 0x0029C440 through its own class
  `Rva0029C440Value::value`. The matched owner of that address in `functions.csv` is
  `?rva0029C440@Rva0029C440@@QAE?AVAsciiString@@H@Z` (`BfmeConv742.cpp`), so the port
  uses that name.
- `drawable`, `position`, `frames` to `rva00410D20`, `rva00411DD0`, `bfmeDelayB`: these
  pairs are different things that stand at the same place in the two texts. In the
  draft they are local variables passed to an `invoke(object, thunk, argument)`
  helper. In the port they are the callees themselves, called as members of
  `Drawable`. `bfmeDelayB` is the pinned name of 0x00410D80. 0x00410D20 and
  0x00411DD0 have only address-based owners.
