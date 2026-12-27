// Open-BFME5 conversions.

extern "C" __declspec(dllimport) void __stdcall AIL_set_stream_reverb_levels(int h, float a, float b);

struct BfmeSub995
{
	char m_bfmePad[0x7c];
	float m_bfmeA;
	float m_bfmeB;
};

struct BfmeMid995
{
	char m_bfmePad[8];
	BfmeSub995 *m_bfmeSub;
};

struct BfmeX995
{
	char m_bfmePad[8];
	int m_bfmeHandle;
	char m_bfmePad2[8];
	BfmeMid995 *m_bfmeMid;
};

struct BfmeArg995
{
	BfmeX995 *m_bfmeX;
};

class BfmeA995
{
public:
	void bfmeGo995A(BfmeArg995 *a);

	char m_bfmePad[0x633];
	char m_bfmeOn;
};

void BfmeA995::bfmeGo995A(BfmeArg995 *a)
{
	if (m_bfmeOn) {
		BfmeX995 *x = a->m_bfmeX;
		BfmeSub995 *s = x->m_bfmeMid->m_bfmeSub;

		AIL_set_stream_reverb_levels(x->m_bfmeHandle, s->m_bfmeB, s->m_bfmeA);
		return;
	}

	AIL_set_stream_reverb_levels(a->m_bfmeX->m_bfmeHandle, 1.0f, 0.0f);
}

// Retail calls ILT 0x00015235 (-> 0x004675F0) from both callers: spell the
// callee as the ledgered ?j_00015235 thunk through a member-pointer call.
extern "C" void __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z")() throw(...);

class BfmeLog995
{
};
typedef void (BfmeLog995::*BfmeLog995Fn)(int a, char *fmt, int n, char *s, int p, int q, int r, int t);

class BfmeDrop995
{
public:
	virtual void bfmeVD0995();
	virtual void bfmeVD1995();
	virtual void bfmeVD2995();
	virtual void bfmeVD3995();
	virtual void bfmeVD4995();
	virtual void bfmeVD5995();
	virtual void bfmeVD6995();
	virtual void bfmeVD7995();
	virtual void bfmeVD8995();
	virtual void bfmeVD9995();
	virtual void bfmeRelease995(void *p);
};

// The global at 0x012F19E8 is EA's
// `WindowManager *g_rva012F19E8WindowManager` (defined in
// game/GameEngine/Source/GameClient/GUI/WindowManager.cpp); BfmeLog995 is
// this TU's view of the same object, so the uses cast.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;
// Retail 0x012f12cc: use the existing data owner; retain the local pointee view.
extern class DisplayStringManager *TheDisplayStringManager;
extern int g_guiFxWindowHandle;
class Rva00510DC0DisplayView;
extern Rva00510DC0DisplayView *Rva00510DC0Display;

void bfmeGo995B(void)
{
	union { void (*fn)(); BfmeLog995Fn call; } target = { __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z") };
	(((BfmeLog995 *)g_rva012F19E8WindowManager)->*target.call)(g_guiFxWindowHandle, "HideToolTip", 0, 0, 0, 0, 0, 0);

	if (reinterpret_cast<void * &>(Rva00510DC0Display)) {
		reinterpret_cast<BfmeDrop995 *>(TheDisplayStringManager)->bfmeRelease995(reinterpret_cast<void * &>(Rva00510DC0Display));
		reinterpret_cast<void * &>(Rva00510DC0Display) = 0;
	}
}


struct BfmeOwner995C
{
	char m_bfmePad[0x250];
	int m_bfmeId;
};

class BfmeC995
{
public:
	void bfmeGo995C(int unused);

	char m_bfmePad[0x34];
	BfmeOwner995C *m_bfmeOwner;
	char m_bfmePad2[0x150];
	int m_bfmeState;
	char m_bfmePad3[0x28];
	char m_bfmeFlag;
};

void BfmeC995::bfmeGo995C(int unused)
{
	if (m_bfmeState != 0xa)
		return;

	union { void (*fn)(); BfmeLog995Fn call; } target = { __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z") };
	(((BfmeLog995 *)g_rva012F19E8WindowManager)->*target.call)(m_bfmeOwner->m_bfmeId, "CallChild", 1,
			"ClosePassword", 0, 0, 0, 0);

	m_bfmeState = 1;
	m_bfmeFlag = 0;
}
