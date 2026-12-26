# TurretStateMachine's destructors at 0x0018C2D0 and 0x0018CF30

- 0x0018C2D0 (11 bytes) stores the vtable 0x0109B828 and tail-jumps to the
  StateMachine destructor. The matched constructor
  `??0TurretStateMachine@@QAE@PAVTurretAI@@PAVObject@@VAsciiString@@@Z`
  (0x0018DB60) installs the same table.
- Slot 0 of 0x0109B828 is ILT 0x00042915, which reaches 0x0018CF30. That body
  calls 0x0018C2D0 through ILT 0x00017CC4.
- `tools/ilt_oracle.py check` CONFIRMS `??1TurretStateMachine@@UAE@XZ` and
  `??_GTurretStateMachine@@UAEPAXI@Z` at these addresses. It CONTRADICTS the
  protected (`MAE`) spellings the ledger and pins used, which came from Zero
  Hour's pool-glue macro.

Slot 2 reaches 0x0018C2F0, which returns the literal "TurretStateMachine".

0x0018C2D0 was `??1Rva0018C2D0TailDtor@@UAE@XZ`, an address-derived placeholder.
