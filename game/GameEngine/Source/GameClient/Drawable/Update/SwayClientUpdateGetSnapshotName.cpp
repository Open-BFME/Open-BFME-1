// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class SwayClientUpdate
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@SwayClientUpdate@@MAEPBDXZ, retail RVA 0x00604540, 6 bytes; table VA 0x011154F0.
const char *SwayClientUpdate::GetSnapshotName()
{
	return "SwayClientUpdate";
}
