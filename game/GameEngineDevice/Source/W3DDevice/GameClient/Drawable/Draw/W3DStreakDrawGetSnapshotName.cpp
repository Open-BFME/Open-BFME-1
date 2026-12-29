// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class W3DStreakDraw
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@W3DStreakDraw@@MAEPBDXZ, retail RVA 0x0077D5C0, 6 bytes; table VA 0x011254A8.
const char *W3DStreakDraw::GetSnapshotName()
{
	return "W3DStreakDraw";
}
