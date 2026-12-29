// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class PlayerList
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@PlayerList@@MAEPBDXZ, retail RVA 0x000DFA60, 6 bytes; table VA 0x01084168.
const char *PlayerList::GetSnapshotName()
{
	return "PlayerList";
}
