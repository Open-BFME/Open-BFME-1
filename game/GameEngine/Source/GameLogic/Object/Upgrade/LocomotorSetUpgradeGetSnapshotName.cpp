// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class LocomotorSetUpgrade
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@LocomotorSetUpgrade@@MAEPBDXZ, retail RVA 0x002D61B0, 6 bytes; table VA 0x010CD0BC.
const char *LocomotorSetUpgrade::GetSnapshotName()
{
	return "LocomotorSetUpgrade";
}
