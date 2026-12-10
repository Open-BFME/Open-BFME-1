// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeBusyERH@BfmePlayersERH@@QAEDXZ=?j_000330dc@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeFindERH@BfmeHostERH@@QAEPAVBfmeModuleERH@@H@Z=?j_0002ae23@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeNameToKeyERH@BfmeKeyGenERH@@QAEHPBD@Z=?j_0003add7@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeRelERH@BfmeLocalERH@@QAEHH@Z=?j_0003e77a@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeStateERH@BfmeModuleERH@@QAEHXZ=?j_0002c39a@@YAXXZ")
class BfmeModuleERH
{
public:
	int bfmeStateERH();
};

class BfmeLocalERH
{
public:
	int bfmeRelERH(int team);
};

class BfmePlayersERH
{
public:
	char bfmeBusyERH();

	unsigned char m_bfmeHeadERH[0xc];
	BfmeLocalERH *m_bfmeLocalERH;
};

// Retail's player-list global at 0x012ED748, spelled canonically so this TU
// links against game/GameEngine/Source/Common/RTS/PlayerList.cpp's definition.
class PlayerList;
extern PlayerList *ThePlayerList;

class BfmeKeyGenERH
{
public:
	int bfmeNameToKeyERH(const char *name);
};

// Retail 0x012ED600 is the name-key generator singleton; the call reaches
// NameKeyGenerator::nameToKey(const char *) through ILT 0x0003ADD7, so read
// it under its one definition, TheNameKeyGenerator (NameKeyGenerator.cpp).
class NameKeyGenerator;
extern NameKeyGenerator *TheNameKeyGenerator;

class BfmeHostERH
{
public:
	int bfmeGoERH();
	BfmeModuleERH *bfmeFindERH(int key);

	unsigned char m_bfmeHeadERH[0x130];
	int m_bfmeFlagsERH;
	unsigned char m_bfmeMidERH[0x108];
	int m_bfmeTeamERH;
};

int BfmeHostERH::bfmeGoERH()
{
	if ((m_bfmeFlagsERH & 0x800) == 0)
		return 0;

	if (((BfmePlayersERH *)ThePlayerList)->bfmeBusyERH())
		return 0;

	if (((BfmePlayersERH *)ThePlayerList)->m_bfmeLocalERH
			->bfmeRelERH(m_bfmeTeamERH) != 0)
		return 0;

	static int s_bfmeKeyERH =
		((BfmeKeyGenERH *)TheNameKeyGenerator)->bfmeNameToKeyERH("SpecialDisguiseUpdate");

	BfmeModuleERH *mod = bfmeFindERH(s_bfmeKeyERH);

	if (mod != 0)
		return mod->bfmeStateERH();

	return 0;
}
