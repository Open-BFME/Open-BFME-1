// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
extern "C" void __identifier("?reg260@BfmeThing78F@@QAEPAXXZ")() throw(...);
class BfmeModuleERH
{
public:
	__forceinline int bfmeStateERH()
	{
		union { void (*symbol)(); int (BfmeModuleERH::*member)(); } call;
		call.symbol = &__identifier("?reg260@BfmeThing78F@@QAEPAXXZ");
		return (this->*call.member)();
	}
};

extern "C" void __identifier("?getRelationship@Player@@QBE?AW4Relationship@@PBVTeam@@@Z")() throw(...);
class BfmeLocalERH
{
public:
	__forceinline int bfmeRelERH(int team)
	{
		union { void (*symbol)(); int (BfmeLocalERH::*member)(int); } call;
		call.symbol = &__identifier("?getRelationship@Player@@QBE?AW4Relationship@@PBVTeam@@@Z");
		return (this->*call.member)(team);
	}
};

extern "C" void __identifier("?inactive@Rva000DF7F0@@QBEHXZ")() throw(...);
class BfmePlayersERH
{
public:
	__forceinline char bfmeBusyERH()
	{
		union { void (*symbol)(); char (BfmePlayersERH::*member)(); } call;
		call.symbol = &__identifier("?inactive@Rva000DF7F0@@QBEHXZ");
		return (this->*call.member)();
	}

	unsigned char m_bfmeHeadERH[0xc];
	BfmeLocalERH *m_bfmeLocalERH;
};

// Retail's player-list global at 0x012ED748, spelled canonically so this TU
// links against game/GameEngine/Source/Common/RTS/PlayerList.cpp's definition.
class PlayerList;
extern PlayerList *ThePlayerList;

extern "C" void __identifier("?nameToKey@NameKeyGenerator@@QAE?AW4NameKeyType@@PBD@Z")() throw(...);
class BfmeKeyGenERH
{
public:
	__forceinline int bfmeNameToKeyERH(const char *name)
	{
		union { void (*symbol)(); int (BfmeKeyGenERH::*member)(const char *); } call;
		call.symbol = &__identifier("?nameToKey@NameKeyGenerator@@QAE?AW4NameKeyType@@PBD@Z");
		return (this->*call.member)(name);
	}
};

// Retail 0x012ED600 is the name-key generator singleton; the call reaches
// NameKeyGenerator::nameToKey(const char *) through ILT 0x0003ADD7, so read
// it under its one definition, TheNameKeyGenerator (NameKeyGenerator.cpp).
class NameKeyGenerator;
extern NameKeyGenerator *TheNameKeyGenerator;

extern "C" void __identifier("?findModule@Object@@IBEPAVModule@@W4NameKeyType@@@Z")() throw(...);
class BfmeHostERH
{
public:
	int bfmeGoERH();
	__forceinline BfmeModuleERH *bfmeFindERH(int key)
	{
		union { void (*symbol)(); BfmeModuleERH * (BfmeHostERH::*member)(int); } call;
		call.symbol = &__identifier("?findModule@Object@@IBEPAVModule@@W4NameKeyType@@@Z");
		return (this->*call.member)(key);
	}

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
