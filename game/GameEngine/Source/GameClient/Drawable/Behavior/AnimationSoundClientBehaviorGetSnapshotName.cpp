// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class AnimationSoundClientBehavior
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AnimationSoundClientBehavior@@MAEPBDXZ, retail RVA 0x00604BC0, 6 bytes; table VA 0x011155A0.
const char *AnimationSoundClientBehavior::GetSnapshotName()
{
	return "AnimationSoundClientBehavior";
}
