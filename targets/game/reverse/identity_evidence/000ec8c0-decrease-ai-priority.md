# 0x000EC8C0 is TeamPrototype::decreaseAIPriorityForFailure

Retired name: `?subtractField@Rva000EC8C0SubtractField@@QAEXXZ` (address-derived).
New name: `?decreaseAIPriorityForFailure@TeamPrototype@@QBEXXZ`.

Facts from the BFME 1 target:

- `ScriptActions::doTeamDecreasePriority` (0x002F3A60, matched) calls ILT
  0x0003DDBB on the team's prototype, then formats "Team '%s' priority
  decreased to %d for failure." with the dword at prototype +0x1C8.
- 0x0003DDBB jumps to 0x000EC8C0, whose 21 bytes are `+0x1C8 -= +0x1D0`.
- `tools/ilt_oracle.py check` of the new name at 0x000EC8C0: CONFIRMED
  (exact, p_false 1.96e-04).

From the Zero Hour source: `TeamPrototype::decreaseAIPriorityForFailure`
subtracts the failure decrease from the production priority.
