# 0x00440B40 is InGameUI::init, not InGameUI::createReplayControl

**Identity.**
- InGameUI's vtable 0x010F5B38 has its SubsystemInterface slot 1 (`init`) route through
  ILT 0x00425027 to 0x00440B40.
- `tools/ilt_oracle.py` CONFIRMS `?init@InGameUI@@UAEXXZ` at 0x00440B40.
- The body loads the InGameUI INI definition, creates the windows and allocates the
  ControlBar, which is `init`'s work.
- Earlier attempt-log verdicts (2026-10) record the same conclusion for this row.
- Extent: `ret` at +0x442, INT3 at +0x443, so 1091 bytes.

**Layout facts used by the body, all from BFME 1 retail:**
- The ControlBar allocation pushes 0x2F8. This matches the end of the matched ControlBar
  constructor view in ControlBarConstructor.cpp.
- The member offsets and vtable slots of `this`, TheGlobalLanguageData, TheDisplay,
  TheTacticalView and TheWindowManager are read from the retail body.

The BFME2-Rebuild donor (9bb461a5) has only a placeholder comment for `InGameUI::init`, so it
contributed nothing.
