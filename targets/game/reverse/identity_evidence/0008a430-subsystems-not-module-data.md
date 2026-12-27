# Six subsystems filed as Zero Hour module data

The rows below matched a Zero Hour `...ModuleData` class by shape: a base
constructor call, a vtable store and a few zeroed dwords. Retail says otherwise.

- Each constructor calls 0x009A1A30, `SubsystemInterface::SubsystemInterface`.
  The factories' own module-data constructors (0x00123970, 0x00124350,
  0x00125AF0, 0x00125B10) call no base constructor and install other tables.
- Each table holds SubsystemInterface's bodies in slots 2, 3, 6, 7 and 8
  (0x009A1A50, 0x00067930, 0x00067940, 0x009A16C0, 0x009A16D0).

| ctor | vtable | slot 0 | dtor | class | proof of the owner |
|---|---|---|---|---|---|
| 0x0006E2B0 | 0x01075D24 | 0x0006E2F0 | 0x0006E320 | HouseColorSystem | GameEngine::init registers this table's object as "TheHouseColorSystem" |
| 0x0008A430 | 0x0107D534 | 0x0008AD20 | 0x0008A450 | GameMessageList | slots 9 to 12 are appendMessage, insertMessage, removeMessage and containsMessageOfType; ILT 0x0000E421, pinned ??1GameMessageList, jumps to the dtor; ??1MessageStream 0x0008AD50 ends in it |
| 0x0008A950 | 0x0107D5BC | 0x0008DDB0 | 0x0008AEA0 | CommandList | GameEngine::init stores the object in TheCommandList; slots 9 to 12 are GameMessageList's; the dtor ends in ILT 0x0000E421 |
| 0x000A71C0 | 0x01080EE0 | 0x000A73F0 | 0x000A7210 | TerrainTypeCollection | registered as "TheTerrainTypes"; slots 1, 4 and 5 were already matched as its init, reset and update |
| 0x0035F0F0 | 0x010E8D28 | 0x0035F120 | 0x0035F110 | VictoryConditionsInterface | ??1VictoryConditions 0x0035F880 stores this table before ??1SubsystemInterface; slots 1, 4, 5 and from 9 on are pure |
| 0x0037CC20 | 0x010EA8D4 | 0x0037CE80 | 0x0037CC50 | EmotionSystem | registered as "TheEmotionSystem"; slot 5 was already matched as its update |

0x0040B190 (vtable 0x010F0648, deleting destructor 0x0040B1D0) is the seventh
body of that shape. Its table belongs to Rva0040B200Subsystem, whose destructor
0x0040B200 stores it. The class name stays address-derived.

The slot bodies follow their table: init, reset and update are slots 1, 4 and 5.

With those rows gone, the names go to the constructors the factories run:
`friend_newModuleData` of DeletionUpdate, HijackerUpdate,
SpawnPointProductionExitUpdate and SupplyCenterProductionExitUpdate each call
the 16 to 29 byte body listed first above.

Two of those tables also give the module data its real destructor. Slot 0 of
0x0108E788 (SpawnPointProductionExitUpdate) reaches 0x00126CF0 through 0x00126CC0,
and slot 0 of 0x0108E7E0 (HijackerUpdate) reaches 0x00126DD0 through 0x00126DA0.
Slots 1 and 2 of both are ModuleData's 0x00113AB0 and 0x00113AC0.

`??0TerrainTypeCollection` had been retracted from 0x000A71C0 because
ctor_vtable.py read table 0x01080EE0 as AnimationSteeringUpdateModuleData's. That
name came from the rows corrected here, so it was no independent witness. The
other reason given, that the body writes +0x08 and not m_terrainList, does not
hold: behind SubsystemInterface's eight bytes m_terrainList is the field at
+0x08. GameEngine::init's "TheTerrainTypes" call decides it, and the tombstone
is lifted.
