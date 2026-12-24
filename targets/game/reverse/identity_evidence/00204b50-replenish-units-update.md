# 0x00204B50 ReplenishUnitsBehavior::update

Target: RVA 0x00204B50..0x00204DC4, 628 bytes, name
`?update@ReplenishUnitsBehavior@@UAE?AW4UpdateSleepTime@@XZ`.
Retired name: `??1ReplenishUnitsBehavior@@UAE@XZ`, given to the raw byte lift in
`ReplenishUnitsBehaviorDestructorThunk.cpp`.

- `ilt_oracle.Oracle().check()` reports CONFIRMED (exact, p_false 1.17e-03) for
  the new name and CONTRADICTED for the retired one.
- `ea_evidence.csv` names the address `ReplenishUnitsBehavior::update` (direct,
  strong).
- The body returns the sleep time 0x3FFFFFFF or the module data field at +0x88. It
  writes no vtable of its own class and destroys no member.
- The complete destructor is the 32-byte body at 0x002043A0. The deleting destructor
  0x002046E0 reaches it through ILT 0x0002CCB4, so its call is not affected.
- The body follows `ReplenishUnitsBehavior::update` in Open-BFME-2.

The compiled C++ is byte-identical to retail over the full 628 bytes.
