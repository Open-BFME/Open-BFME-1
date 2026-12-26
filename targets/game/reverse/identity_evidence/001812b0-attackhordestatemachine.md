# AttackHordeStateMachine: constructor 0x001812B0, destructors 0x0016ABA0 and 0x0016E5D0

These carried `Rva001812B0AIHordeMachine`, `Rva0016ABA0TailDtor` and a generated
dump name. BFME 1 evidence that they are one class, AttackHordeStateMachine:

- The constructor 0x001812B0 installs the vtable 0x01097238, and 0x0016ABA0
  stores the same table before tail-jumping to the StateMachine destructor.
- Slot 2 of 0x01097238 is ILT 0x0001BEDC, which reaches 0x0016ABB0. That body
  returns the literal "AttackHordeStateMachine". The sibling table 0x010971D0
  works the same way for AttackMeleeStateMachine (0x0016AB60).
- Slot 0 is ILT 0x000060C8, which reaches 0x0016E5D0, a scalar-deleting
  destructor.
- `tools/ilt_oracle.py check` CONFIRMS the constructor name at 0x001812B0,
  `??1AttackHordeStateMachine@@MAE@XZ` at 0x0016ABA0 and
  `??_GAttackHordeStateMachine@@MAEPAXI@Z` at 0x0016E5D0. It CONTRADICTS the
  public spellings and every AIHordeMachine spelling.

"AIHordeMachine", the string AIAttackState::createAttackMachine passes, is the
instance's debug name, not the class.

Donor, as a lead only: Open-BFME-2 has an AttackHordeStateMachine unit.
