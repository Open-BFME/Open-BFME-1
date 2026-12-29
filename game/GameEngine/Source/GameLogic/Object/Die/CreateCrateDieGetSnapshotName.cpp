// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class CreateCrateDie
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@CreateCrateDie@@MAEPBDXZ, retail RVA 0x00253EC0, 6 bytes; table VA 0x010B29CC.
const char *CreateCrateDie::GetSnapshotName()
{
	return "CreateCrateDie";
}
