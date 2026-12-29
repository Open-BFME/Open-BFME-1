// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class ExperienceTracker
{
public:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@ExperienceTracker@@UAEPBDXZ, retail RVA 0x001B2370, 6 bytes; table VA 0x0109C990.
const char *ExperienceTracker::GetSnapshotName()
{
	return "ExperienceTracker";
}
