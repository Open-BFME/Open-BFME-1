// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class SpawnUnitBehavior
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@SpawnUnitBehavior@@MAEPBDXZ, retail RVA 0x0020D170, 6 bytes; table VA 0x010A6F94.
const char *SpawnUnitBehavior::GetSnapshotName()
{
	return "SpawnUnitBehavior";
}
