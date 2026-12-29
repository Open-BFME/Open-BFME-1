// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class CivilianSpawnCollide
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@CivilianSpawnCollide@@MAEPBDXZ, retail RVA 0x00217430, 6 bytes; table VA 0x010AA21C.
const char *CivilianSpawnCollide::GetSnapshotName()
{
	return "CivilianSpawnCollide";
}
