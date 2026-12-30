// Open-BFME5 conversions.

class BfmeA1020
{
public:
	virtual void bfmeVA01020();
	virtual void bfmeVA11020();
	virtual void bfmeVA21020();
	virtual void bfmeVA31020();
	virtual void bfmeVA41020();
	virtual void bfmeVA51020();
	virtual void bfmeVA61020();
	virtual void bfmeVA71020();
	virtual void bfmeVA81020();
	virtual void bfmeVA91020();
	virtual void bfmeVA101020();
	virtual void bfmeVA111020();
	virtual void bfmeVA121020();
	virtual void bfmeVA131020();
	virtual void bfmeVA141020();
	virtual void bfmeVA151020();
	virtual void bfmeVA161020();
	virtual void bfmeVA171020();
	virtual void bfmeVA181020();
	virtual void bfmeVA191020();
	virtual void bfmeVA201020();
	virtual void bfmeVA211020();
	virtual void bfmeVA221020();
	virtual void bfmeVA231020();
	virtual void bfmeVA241020();
	virtual void bfmeVA251020();
	virtual void bfmeVA261020();
	virtual void bfmeVA271020();
	virtual void bfmeVA281020();
	virtual void bfmeVA291020();
	virtual void bfmeVA301020();
	virtual void bfmeVA311020();
	virtual void bfmeVA321020();
	virtual void bfmeVA331020();
	virtual void bfmeVA341020();
	virtual void bfmeVA351020();
	virtual void bfmeVA361020();
	virtual void bfmeVA371020();
	virtual void bfmeVA381020();
	virtual void bfmeVA391020();
	virtual void bfmeVA401020();
	virtual void bfmeVA411020();
	virtual void bfmeVA421020();
	virtual void bfmeVA431020();
	virtual void bfmeVA441020();
	virtual void bfmeVA451020();
	virtual void bfmeVA461020();
	virtual void bfmeVA471020();
	virtual void bfmeVA481020();
	virtual void bfmeVA491020();
	virtual void bfmeVA501020();
	virtual void bfmeVA511020();
	virtual void bfmeVA521020();
	virtual void bfmeVA531020();
	virtual void bfmeVA541020();
	virtual void bfmeVA551020();
	virtual void bfmeVA561020();
	virtual void bfmeVA571020();
	virtual void bfmeVA581020();
	virtual void bfmeClear1020();
};

// Retail's global at 0x012F1270 is `Display *TheDisplay`, defined once in
// game/GameEngine/Source/GameClient/Display.cpp.  This TU keeps its own
// TU-local view of the pointee and casts at the uses.
class Display;
extern Display *TheDisplay;

class BfmeG1020
{
public:
	void bfmeGo1020G(void);

	char m_bfmePad[8];
	int m_bfmeVal;
};

void BfmeG1020::bfmeGo1020G(void)
{
	((BfmeA1020 *)TheDisplay)->bfmeClear1020();
	m_bfmeVal = 0;
}

class BfmeH1020
{
public:
	void bfmeGo1020H(void);

	char m_bfmePad[8];
	int m_bfmeVal;
	char m_bfmePad2[4];
	char m_bfmeFlag;
};

void BfmeH1020::bfmeGo1020H(void)
{
	((BfmeA1020 *)TheDisplay)->bfmeClear1020();

	int z = 0;

	m_bfmeFlag = (char)z;
	m_bfmeVal = z;
}

// Retail calls ILT 0x00027237 (-> ExperienceLevelSystem::gainLevel at
// 0x00381050); spell the callee as the ledgered ?j_00027237 thunk through a
// member-pointer call.
extern void j_00027237();

class BfmeJ1020
{
};
typedef void (BfmeJ1020::*BfmeJ1020Fn)(int a, bool on);

// Retail 0x012F0888: use the existing data owner; retain the local pointee view.
extern class ExperienceLevelSystem *TheExperienceLevelSystem;

int bfmeGo1020I(int a, void *b)
{
	union { void (*fn)(); BfmeJ1020Fn call; } target = { j_00027237 };
	(reinterpret_cast<BfmeJ1020 *>(TheExperienceLevelSystem)->*target.call)(a, b != 0);
	return 1;
}

class BfmeM1020;

class BfmeN1020
{
public:
	virtual void bfmeVN01020();
	virtual void bfmeVN11020();
	virtual void bfmeVN21020();
	virtual void bfmeVN31020();
	virtual void bfmeVN41020();
	virtual void bfmeVN51020();
	virtual void bfmeVN61020();
	virtual void bfmeVN71020();
	virtual void bfmeVN81020();
	virtual void bfmeVN91020();
	virtual void bfmeVN101020();
	virtual void bfmeVN111020();
	virtual void bfmeVN121020();
	virtual void bfmeVN131020();
	virtual void bfmeVN141020();
	virtual void bfmeVN151020();
	virtual void bfmeVN161020();
	virtual void bfmeVN171020();
	virtual void bfmeVN181020();
	virtual void bfmeVN191020();
	virtual void bfmeVN201020();
	virtual void bfmeVN211020();
	virtual void bfmeVN221020();
	virtual void bfmeVN231020();
	virtual void bfmeVN241020();
	virtual void bfmeVN251020();
	virtual void bfmeVN261020();
	virtual void bfmeVN271020();
	virtual void bfmeVN281020();
	virtual void bfmeVN291020();
	virtual void bfmeVN301020();
	virtual void bfmeVN311020();
	virtual void bfmeVN321020();
	virtual void bfmeVN331020();
	virtual void bfmeVN341020();
	virtual void bfmeVN351020();
	virtual void bfmeVN361020();
	virtual void bfmeVN371020();
	virtual void bfmeVN381020();
	virtual void bfmeVN391020();
	virtual void bfmeVN401020();
	virtual void bfmeVN411020();
	virtual void bfmeVN421020();
	virtual void bfmeVN431020();
	virtual void bfmeReg1020(BfmeM1020 *p);
};

class GameWindowManager;
extern GameWindowManager *TheWindowManager;

class BfmeM1020
{
public:
	void bfmeGo1020M(int unused);

	char m_bfmePad[0x258];
	int m_bfmeState;
};

void BfmeM1020::bfmeGo1020M(int unused)
{
	reinterpret_cast<BfmeN1020 *>(TheWindowManager)->bfmeReg1020(this);
	m_bfmeState = 1;
}

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?bfmeGo1020M@BfmeM1020@@QAEXH@Z" )();
// ?rva005701D0@BfmeAptScreenScoreScreen@@QAEXPBD@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?rva005701D0@BfmeAptScreenScoreScreen@@QAEXPBD@Z" )()
{
	__identifier( "?bfmeGo1020M@BfmeM1020@@QAEXH@Z" )();
}
