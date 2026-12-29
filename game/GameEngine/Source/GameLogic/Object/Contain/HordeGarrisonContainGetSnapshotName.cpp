// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class HordeGarrisonContain
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@HordeGarrisonContain@@MAEPBDXZ, retail RVA 0x00249070, 6 bytes; table VA 0x010AFDC0.
const char *HordeGarrisonContain::GetSnapshotName()
{
	return "HordeGarrisonContain";
}
