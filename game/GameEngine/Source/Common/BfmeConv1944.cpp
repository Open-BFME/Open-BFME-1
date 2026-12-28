extern "C" void __identifier("?copyStringAt254@Rva00465550Host@@QAE?AV?$BFMERetailStringBase@D@@XZ")() throw(...);
extern "C" void __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z")() throw(...);
extern "C" void __identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ")() throw(...);
extern "C" char __identifier("?g_bfmeEmptyAscii@@3QBDB")[];
#define g_bfmeEmptyEHR __identifier("?g_bfmeEmptyAscii@@3QBDB")

struct BfmeStrDataEHR
{
	int m_bfmeRefEHR;
	int m_bfmeLenEHR;
	char m_bfmeTextEHR[1];
};

class BfmeStrEHR
{
public:
	~BfmeStrEHR() { releaseBuffer(); }

	const char *bfmeTextEHR() const
	{
		return m_bfmeDataEHR ? m_bfmeDataEHR->m_bfmeTextEHR : g_bfmeEmptyEHR;
	}

	BfmeStrDataEHR *m_bfmeDataEHR;

private:
	__forceinline void releaseBuffer() { union { void (*raw)(); void (BfmeStrEHR::*call)(); } u; u.raw = __identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ"); (this->*u.call)(); }
};

class BfmeObjEHR
{
public:
	__forceinline BfmeStrEHR bfmeNameEHR() { union { void (*raw)(); BfmeStrEHR (BfmeObjEHR::*call)(); } u; u.raw = __identifier("?copyStringAt254@Rva00465550Host@@QAE?AV?$BFMERetailStringBase@D@@XZ"); return (this->*u.call)(); }

	unsigned char m_bfmeHeadEHR[0x268];
	BfmeStrEHR m_bfmeTagEHR;
};

class BfmeMgrEHR
{
public:
	__forceinline void bfmeAddEHR(void * a0, const char * a1, int a2, const char * a3, int a4, int a5, int a6, int a7) { union { void (*raw)(); void (BfmeMgrEHR::*call)(void *, const char *, int, const char *, int, int, int, int); } u; u.raw = __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z"); (this->*u.call)(a0, a1, a2, a3, a4, a5, a6, a7); }
};

// Retail's WindowManager global at 0x012F19E8, under the one linked-build
// spelling.  BfmeMgrEHR above is this TU's view of the same object.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

static inline BfmeMgrEHR *bfmeMgrEHRView(void)
{
	return (BfmeMgrEHR *)g_rva012F19E8WindowManager;
}

extern "C" void *__identifier("?bfmeAptLevel00465CE0@@YAHPAVBfmeH1065@@@Z")(BfmeObjEHR *obj) throw(...);
#define bfmeWinEHR __identifier("?bfmeAptLevel00465CE0@@YAHPAVBfmeH1065@@@Z")

void bfmeReportEHR(BfmeObjEHR *obj)
{
	if (obj == 0)
		return;

	void *win = bfmeWinEHR(obj);
	bfmeMgrEHRView()->bfmeAddEHR(win, obj->m_bfmeTagEHR.bfmeTextEHR(), 1,
		obj->bfmeNameEHR().bfmeTextEHR(), 0, 0, 0, 0);
}
