# Three BridgeScaffoldBehavior slots, AIPlayer::selectSkillset and a Matrix3D copy

Seven short accessors sat at addresses that belong to other classes. Retail does
not fold equal bodies, so the vtables below decide each one.

## BridgeScaffoldBehaviorInterface table, file offset 0x00CA292C

| Slot | Body | Name |
|---|---|---|
| 0 | `0x001F5860` | `setPositions` |
| 1 | `0x001F58C0` | `setMotion` |
| 2 | `0x001F5AD0` | `getCurrentMotion` |
| 3 | `0x001F5940` | `reverseMotion` |
| 4 | `0x001F5AE0` | `setLateralSpeed` |
| 5 | `0x001F5AF0` | `setVerticalSpeed` |

The slot order and the field offsets `+0x04`, `+0x2C` and `+0x30` are those of
`BridgeScaffoldBehavior.h`. `ilt_oracle.py check` answers CONFIRMED for all three
new names and CONTRADICTED for `GeometryInfo::getGeomType`,
`PathfindLayer::setZone` and `Locomotor::setCloseEnoughDist`, which held these
addresses. Those three have no known retail address now; they stay header inlines.

## AIPlayer tables, file offsets 0x00C968EC and 0x00C96FEC

Both slots after `repairStructure` and before `checkReadyTeams` hold
`0x00160EA0`. The reference header declares `selectSkillset` there, and the
oracle confirms it. The body writes `+0x30`, the selector offset the matched
`doUpgradesAndSkills` reads. `0x001E1040` writes `+0x34` and only carried the name
because AIPlayer.cpp compiles the Zero Hour layout.

## Left-over copies

- `0x00131DB0` follows the `Set_X_Translation` and `Set_Y_Translation` copies at
  `0x00131D90` and `0x00131DA0`. The oracle confirms
  `Matrix3D::Set_Z_Translation`, whose row is `0x000C8F00`, so this is a `dup_` row.
- `0x001E1040` has no caller and no known name. It is a `dup_` row with
  `Script::setFrameToEvaluate`'s bytes.
