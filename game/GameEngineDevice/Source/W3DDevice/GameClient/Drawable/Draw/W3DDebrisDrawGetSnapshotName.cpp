// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class W3DDebrisDraw
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@W3DDebrisDraw@@MAEPBDXZ, retail RVA 0x00750640, 6 bytes; table VA 0x01121EC0.
const char *W3DDebrisDraw::GetSnapshotName()
{
	return "W3DDebrisDraw";
}
