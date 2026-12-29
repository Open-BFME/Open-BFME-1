// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class W3DRenderObjectSnapshot
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@W3DRenderObjectSnapshot@@MAEPBDXZ, retail RVA 0x006BCE00, 6 bytes; table VA 0x0111D024.
const char *W3DRenderObjectSnapshot::GetSnapshotName()
{
	return "W3DRenderObjectSnapshot";
}
