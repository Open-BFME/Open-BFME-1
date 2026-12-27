# The class slots of four subsystems GameEngine::init builds in place

GameEngine::init (0x00079060) constructs each object inline, stores the vtable
below and registers it under the name shown. The table's entries, read through
retail's ILT, are the bodies of that class. SubsystemInterface's own table
(0x01141640) has the destructor in slot 0, init in 1, reset in 4 and update in 5;
slots 1, 4 and 5 are pure there, so each class must supply them. The remaining
slots (2, 3, 6, 7, 8) are SubsystemInterface's own bodies in all four tables.

| vtable | registered as | slot 0 | init | reset | update |
|---|---|---|---|---|---|
| 0x01075FC4 | ThePlayerAITypeSet | 0x00078D60, calls 0x00078D90 | 0x00078CF0 | 0x00078D00 | 0x00078D10 |
| 0x01075F6C | TheAttributeModifierStore | 0x00077530, calls 0x00077560 | 0x0036B760 | 0x00076F60 | 0x00076F70 |
| 0x01075D24 | TheHouseColorSystem | 0x0006E2F0, calls 0x0006E320 | 0x0039B760 | 0x0006E2D0 | 0x0006E2E0 |
| 0x01075AD8 | TheSplineService | 0x0006B110, calls 0x0006B140 | 0x003A1070 | 0x0006B0F0 | 0x0006B100 |

Ten of the twelve slot bodies are a single `ret`. 0x0036B760 jumps to
Rva0036B6B0OwnedPointerCollection::clearOwnedRecords with the same `this`.
0x0039B760 jumps to 0x00900960. Each address appears in one table only, so the
old names (`dup_...`, `Rva...Noop`, a generated thunk) said nothing about an
owner that this contradicts.

The two destructors 0x00078D90 and 0x00077560 destroy a vector at +8 and then
the SubsystemInterface base, and only these classes' deleting destructors call
them.

Open: 0x0006E2F0 and 0x0006E320 are filed as HijackerUpdateModuleData. This
table says they belong to TheHouseColorSystem's class. That is not changed here.
