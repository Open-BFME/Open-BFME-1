// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class WallUpgradeUpdate
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@WallUpgradeUpdate@@MAEPBDXZ, retail RVA 0x002B2350, 6 bytes; table VA 0x010C529C.
const char *WallUpgradeUpdate::GetSnapshotName()
{
	return "WallUpgradeUpdate";
}
