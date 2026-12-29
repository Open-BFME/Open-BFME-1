// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class GameStateMap
{
public:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@GameStateMap@@UAEPBDXZ, retail RVA 0x00112A20, 6 bytes; table VA 0x01089630.
const char *GameStateMap::GetSnapshotName()
{
	return "GameStateMap";
}
