// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class BaseHeightMapRenderObjClass
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@BaseHeightMapRenderObjClass@@MAEPBDXZ, retail RVA 0x006CFA40, 6 bytes; table VA 0x0111D890.
const char *BaseHeightMapRenderObjClass::GetSnapshotName()
{
	return "BaseHeightMapRenderObjClass";
}
