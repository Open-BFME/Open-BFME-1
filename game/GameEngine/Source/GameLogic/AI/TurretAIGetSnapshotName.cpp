// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class TurretStateMachine
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@TurretStateMachine@@MAEPBDXZ, retail RVA 0x0018C2F0, 6 bytes; table VA 0x0109B828.
const char *TurretStateMachine::GetSnapshotName()
{
	return "TurretStateMachine";
}

class TurretAI
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@TurretAI@@MAEPBDXZ, retail RVA 0x0018D6E0, 6 bytes; table VA 0x0109BBF4.
const char *TurretAI::GetSnapshotName()
{
	return "TurretAI";
}
