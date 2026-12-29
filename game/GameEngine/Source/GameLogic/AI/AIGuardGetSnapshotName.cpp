// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class AIGuardReturnState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIGuardReturnState@@MAEPBDXZ, retail RVA 0x0015CFB0, 6 bytes; table VA 0x010962C8.
const char *AIGuardReturnState::GetSnapshotName()
{
	return "AIGuardReturnState";
}

class AIGuardAttackAggressorState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIGuardAttackAggressorState@@MAEPBDXZ, retail RVA 0x0015D100, 6 bytes; table VA 0x010963A0.
const char *AIGuardAttackAggressorState::GetSnapshotName()
{
	return "AIGuardAttackAggressorState";
}
