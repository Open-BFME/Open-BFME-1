// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class LuaSpyData
{
public:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@LuaSpyData@@UAEPBDXZ, retail RVA 0x0027EEC0, 6 bytes; table VA 0x010BA790.
const char *LuaSpyData::GetSnapshotName()
{
	return "LuaSpyData";
}
