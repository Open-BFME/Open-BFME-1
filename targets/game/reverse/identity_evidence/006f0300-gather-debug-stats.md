# W3DDisplay::gatherDebugStats: full decorated name for 0x006F0300

Target: RVA `006F0300`, 4490 bytes, last byte is the `ret` at `006F1489`.

The ledger row carried the cut-off spelling `?gatherDebugStats@W3DDisplay@@`,
which has no access, calling convention or argument part and so is not a name
the compiler can emit. The full name is `?gatherDebugStats@W3DDisplay@@IAEXXZ`.

- `tools/ilt_oracle.py check` returns CONFIRMED for the full name.
- `symbols.csv` already pins the full name to `006F0300`.
- `W3DDisplay::draw` (`006F3FC0`) calls it with only ECX set, after comparing the
  debug display callback, as Zero Hour's `draw` does.
- The body fills the display strings with the texts of Zero Hour's
  `gatherDebugStats` ("FPS: %.2f, ...", "Camera zoom: ...", "Select Info: ...").
- The compiled C++ body equals the retail bytes.

The method is the same one; only the spelling of the row changes.
