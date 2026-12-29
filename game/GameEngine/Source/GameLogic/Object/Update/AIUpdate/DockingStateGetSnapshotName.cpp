// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class DockingState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@DockingState@@MAEPBDXZ, retail RVA 0x002C6240, 6 bytes; table VA 0x010C93F8.
const char *DockingState::GetSnapshotName()
{
	return "DockingState";
}
