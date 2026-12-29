// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class AIPlayer
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIPlayer@@MAEPBDXZ, retail RVA 0x00160E40, 6 bytes; table VA 0x010968B0.
const char *AIPlayer::GetSnapshotName()
{
	return "AIPlayer";
}

class TeamInQueue
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@TeamInQueue@@MAEPBDXZ, retail RVA 0x00160F70, 6 bytes; table VA 0x01096940.
const char *TeamInQueue::GetSnapshotName()
{
	return "TeamInQueue";
}
