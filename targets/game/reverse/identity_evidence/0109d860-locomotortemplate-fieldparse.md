# LocomotorTemplate's INI field table at VA 0x0109D860

- The matched `?parseLocomotorTemplateDefinition@LocomotorStore@@SAXPAVINI@@@Z`
  (0x001BAEC0) pushes 0x0109D860 as the field table for the LocomotorTemplate it
  has just built. Zero Hour's source does the same through
  LocomotorTemplate::getFieldParse, which it inlines.
- The table holds 82 entries and a zero terminator, 1328 bytes. The keys are Zero
  Hour's locomotor keys plus BFME's own (LookAheadMult, SlowTurnRadius,
  ChargeSpeed, the Swoop* and BackingUp* keys).
- Every callback word is an ILT thunk to a function the ledger already names:
  eleven INI parsers and `parseCanMoveBackwards` (0x001B41E0).
- Four entries point to null-terminated name lists in .data:

  | VA | Key | Entries |
  | --- | --- | --- |
  | 0x012ACEE4 | Appearance | 10 |
  | 0x012ACF10 | ZAxisBehavior | 9 |
  | 0x012ACF84 | FormationPriority | 14 |
  | 0x012ACFC0 | Surfaces | 7 |

  They take Zero Hour's names for the lists behind the same keys (its key is
  GroupMovementPriority where BFME has FormationPriority). The contents are
  BFME's.
- Retail gives AeleronCorrectionRate offset 0x10C, the offset of
  ElevatorCorrectionRate, and not 0x114. The table keeps retail's value.

The name LocomotorTemplateFieldParse is ours: Zero Hour has a function-local
static, `TheFieldParse`, which the data ledger cannot own.

Lead: the six-byte body at 0x001B4230 returns this table, and ilt_oracle CONFIRMS
`?getFieldParse@LocomotorTemplate@@QBEPBUFieldParse@@XZ` there. Its row still
carries an address name.
