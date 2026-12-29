// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class LivingWorldCampaignManager
{
public:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@LivingWorldCampaignManager@@UAEPBDXZ, retail RVA 0x003B5150, 6 bytes; table VA 0x010ECB64.
const char *LivingWorldCampaignManager::GetSnapshotName()
{
	return "LivingWorldCampaignManager";
}
