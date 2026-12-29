// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class GiantBirdGuardIdleState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@GiantBirdGuardIdleState@@MAEPBDXZ, retail RVA 0x002C04C0, 6 bytes; table VA 0x010C7BB8.
const char *GiantBirdGuardIdleState::GetSnapshotName()
{
	return "GiantBirdGuardIdleState";
}
