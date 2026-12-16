# 0x001FCD40 is AICommandInterface::aiMoveAwayFromUnit

Facts from BFME 1 retail evidence:

- `symbols.csv` pins `?aiMoveAwayFromUnit@AICommandInterface@@QAEXPAVObject@@
  W4CommandSourceType@@@Z` to ILT 0x0000B627; the ILT's `jmp` lands on
  0x001FCD40 (gen-thunk `?j_0000b627@@YAXXZ`, target FUN_005fcd40).
- The pin's own caller is the matched move-allies cell callback at 0x003EC070
  (PathfindMoveAlliesCellCallbackEc070.cpp), which calls ILT 0x0000B627 with
  CMD_FROM_AI on a blocking ally -- the Zero Hour twin
  (`Pathfinder::moveAlliesDestinationCallback`) calls
  `ai->aiMoveAwayFromUnit(obj, CMD_FROM_AI)` at that point.
- The 203-byte body constructs AICommandParms with command 0x34, stores the
  object at m_obj (+0x14) and dispatches through vtable slot 0 (aiDoCommand):
  Zero Hour's inline aiMoveAwayFromUnit, line for line. In the AI.h command
  enum the tree compiles (shims/aicommandoutofline/GameLogic/AI.h, from
  AICMD_MOVE_TO_POSITION = 0) AICMD_MOVE_AWAY_FROM_UNIT is ordinal 52 = 0x34.
- A second matched caller, 0x001FCE70 (BfmeConv1710.cpp), also reaches it
  through ILT 0x0000B627 with CMD_FROM_AI.

Retired placeholder: `?bfmeCommand52@AICommandInterface@@QAEXPAVObject@@
W4CommandSourceType@@@Z` (AICommandInterfaceUnnamedBfmeCommands.cpp), whose
own notes said no caller had been recovered.

BFME keeps the body out of line. AIPathfind.cpp and AIUpdate.cpp compile an
AI.h that still defines the Zero Hour inline, and each emitted a 126-byte
non-retail COMDAT of it (link queue row ?aiMoveAwayFromUnit, losers); their
calls now go through ILT 0x0000B627, as AIUpdate's matched
privateMoveAwayFromUnit already did. Declaring it out of line in
shims/aicommandoutofline/GameLogic/AI.h is the cleaner repair, but on
2026-12-16 that shim's scoped header gate was red on pre-existing DIR32
debts in Object.cpp (getModuleNameKey static-local guards vs the
?g_Va012EF5xx data rows) and WeaponSet.cpp (__TI1?AVXferException@@).
