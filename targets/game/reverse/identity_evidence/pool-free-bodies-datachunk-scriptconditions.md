# DataChunkInput::clearChunkStack and ScriptConditions::reset

Both Zero Hour bodies end in deleteInstance(). Retail spells that as a plain
delete through table slot 0 (matched WeaponStore::createAndFireTempWeapon,
0x001EA940, and RecorderClass::writeToFile, 0x00098210, do the same). With that
one change each Zero Hour body compiles to retail's bytes at one address.

## 0x00102640, 41 bytes
Old name ?clearChain@Rva00102640Owner@@QAEXXZ, new name
?clearChunkStack@DataChunkInput@@IAEXXZ.
- Deletes a linked chain headed at this+0x1C, then nulls the head; the Zero Hour
  body with the project's DataChunkInput layout is identical.
- It lies among matched DataChunk bodies (writeInt 0x00102560 .. getChunkVersion
  0x00102720), directly before DataChunkInput::reset (0x00102680), and
  ea_evidence.csv places 0x00102640 in Common/System/DataChunk.cpp.
- No direct call was found in retail; the callers' copies may be inlined.

## 0x003220C0, 27 bytes
Old name ?Shutdown@ShdRendererClass@@SAXXZ, new name
?reset@ScriptConditions@@UAEXXZ.
- Its only table reference (through ILT 0x00021693) is at RVA 0x00CE1F54, slot 4
  of the ScriptConditions table whose slot 0 is ??_GScriptConditions
  (0x00324570). Slot 4 is reset in the SubsystemInterface tables
  (SpecialPowerStore's slot 4 is its matched reset).
- It lies between the TransportStatus constructor (0x00322050) and the
  ScriptConditions evaluators (0x00322260), far from the wwshade library.
- Deletes a static pointer and nulls it: Zero Hour's s_transportStatuses. The old
  name matched because ShdRendererClass::Shutdown has the same shape.
