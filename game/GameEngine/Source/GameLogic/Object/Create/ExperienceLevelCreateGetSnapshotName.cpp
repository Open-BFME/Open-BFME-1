// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class ExperienceLevelCreate
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@ExperienceLevelCreate@@MAEPBDXZ, retail RVA 0x0024F5A0, 6 bytes; table VA 0x010B151C.
const char *ExperienceLevelCreate::GetSnapshotName()
{
	return "ExperienceLevelCreate";
}
