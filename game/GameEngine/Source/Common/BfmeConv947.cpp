// Open-BFME5 conversions.

struct BfmeSrc947
{
	char m_bfmePad[0xc];
	int m_bfmeVal;
};

extern "C" char __identifier( "??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@" )[];
extern "C" char __identifier( "??_7Rva005E9800@@6B@" )[];
extern "C" char __identifier( "??_7Rva005EA850@@6BV3Slot0N@@@" )[];
extern "C" char __identifier( "??_7Rva005EA850@@6BV3Slot1@@@" )[];
extern "C" char __identifier( "??_7Rva005EA850@@6B@" )[];

class BfmeThing947A
{
public:
	BfmeThing947A(void *a, BfmeSrc947 *b);
	char *volatile m_bfme00;
	void *volatile m_bfme04;
	char *volatile m_bfme08;
	char *volatile m_bfme0c;
	volatile int m_bfme10;
};

BfmeThing947A::BfmeThing947A(void *a, BfmeSrc947 *b)
{
	m_bfme04 = a;
	m_bfme08 = __identifier( "??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@" );
	m_bfme0c = __identifier( "??_7Rva005E9800@@6B@" );
	m_bfme10 = 0;
	m_bfme00 = __identifier( "??_7Rva005EA850@@6BV3Slot0N@@@" );
	m_bfme08 = __identifier( "??_7Rva005EA850@@6BV3Slot1@@@" );
	m_bfme0c = __identifier( "??_7Rva005EA850@@6B@" );
	m_bfme10 = b->m_bfmeVal;
}

extern "C" char __identifier( "??_7?$CategoryModuleInfo@$06@FXParticleSystem@@6B@" )[];
extern "C" char __identifier( "??_7Rva005E9C70@@6B@" )[];
extern "C" char __identifier( "??_7Rva005EAD10@@6BV3Slot0N@@@" )[];
extern "C" char __identifier( "??_7Rva005EAD10@@6BV3Slot1@@@" )[];
extern "C" char __identifier( "??_7Rva005EAD10@@6B@" )[];

class BfmeThing947B
{
public:
	BfmeThing947B(void *a, BfmeSrc947 *b);
	char *volatile m_bfme00;
	void *volatile m_bfme04;
	char *volatile m_bfme08;
	char *volatile m_bfme0c;
	volatile int m_bfme10;
};

BfmeThing947B::BfmeThing947B(void *a, BfmeSrc947 *b)
{
	m_bfme04 = a;
	m_bfme08 = __identifier( "??_7?$CategoryModuleInfo@$06@FXParticleSystem@@6B@" );
	m_bfme0c = __identifier( "??_7Rva005E9C70@@6B@" );
	m_bfme10 = 0;
	m_bfme00 = __identifier( "??_7Rva005EAD10@@6BV3Slot0N@@@" );
	m_bfme08 = __identifier( "??_7Rva005EAD10@@6BV3Slot1@@@" );
	m_bfme0c = __identifier( "??_7Rva005EAD10@@6B@" );
	m_bfme10 = b->m_bfmeVal;
}

struct BfmeObj947C
{
	char m_bfmePad[0x254];
	char m_bfmeFlag;
	char m_bfmePad2[7];
	int m_bfmeVal;
};

struct BfmeAux947C
{
	char m_bfmePad[0x50];
	char m_bfmeFlag;
};

class Rva00465B80
{
public:
	void apply();
};

class BfmeAptScreenQuitMenu;
extern BfmeAptScreenQuitMenu *g_obj12F4B40;
// retail 0x012F4B58: the one identity of that address is the shell singleton
// ?TheShell@@3PAVShell@@A.  The view above is this TU's own layout of it, so
// the reference carries the defining name and the view is selected by a cast.
class Shell;
extern Shell *TheShell;
// retail 0x012F19E8: the canonical spelling is
// ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A, defined once in
// game/GameEngine/Source/GameClient/GUI/WindowManager.cpp. This TU reaches the
// same address through its own Rva00465B80 view, so it casts at the use; the
// view keeps the callee's mangled spelling
// ?apply@Rva00465B80@@QAEXXZ.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;
void showQuitMenu();

void bfmeGo947C(void)
{
	BfmeObj947C *p = reinterpret_cast<BfmeObj947C * &>(g_obj12F4B40);
	if (p) {
		if (p->m_bfmeFlag)
			return;
		p->m_bfmeFlag = 1;
		reinterpret_cast<BfmeObj947C * &>(g_obj12F4B40)->m_bfmeVal = 0;
		((BfmeAux947C *)TheShell)->m_bfmeFlag = 1;
		((Rva00465B80 *)g_rva012F19E8WindowManager)->apply();
	} else {
		showQuitMenu();
	}
}

// Retail 0x00569D80, 68 bytes: a second copy of the body above, called from
// CommandXlat.
void rva00569D80()
{
	BfmeObj947C *p = reinterpret_cast<BfmeObj947C * &>(g_obj12F4B40);
	if (p) {
		if (p->m_bfmeFlag)
			return;
		p->m_bfmeFlag = 1;
		reinterpret_cast<BfmeObj947C * &>(g_obj12F4B40)->m_bfmeVal = 0;
		((BfmeAux947C *)TheShell)->m_bfmeFlag = 1;
		((Rva00465B80 *)g_rva012F19E8WindowManager)->apply();
	} else {
		showQuitMenu();
	}
}
