// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class AIGuardRetaliateReturnState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIGuardRetaliateReturnState@@MAEPBDXZ, retail RVA 0x0015EC90, 6 bytes; table VA 0x01096520.
const char *AIGuardRetaliateReturnState::GetSnapshotName()
{
	return "AIGuardRetaliateReturnState";
}
