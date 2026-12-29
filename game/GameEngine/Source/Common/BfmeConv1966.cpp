// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeFindESA@BfmeOwnerESA@@QAEPAVBfmeRecESA@@PAVBfmeKeyESA@@@Z=?rva003C8A50@LivingWorldRegionManager@@QAEPAVLivingWorldRegion@@ABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?bfmeRangeESA@BfmeRecESA@@QAE?AUBfmePairESA@@XZ=?j_000345ae@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeSetESA@BfmeStrESA@@QAEXABV1@@Z=?set@?$StringBase@D@@QAEXABV1@@Z")
struct BfmePairESA
{
	int m_bfmeAESA;
	int m_bfmeBESA;
};

class BfmeStrESA
{
public:
	void bfmeSetESA(const BfmeStrESA &other);

	void *m_bfmeDataESA;
};

// retail 0x01336E50 is ?TheEmptyString@AsciiString@@2V1@A, defined by
// Common/System/AsciiString.cpp; this TU only passes its address (the pinned
// g_bfmeDefaultESA stand-in resolved nothing).
extern "C" BfmeStrESA __identifier("?TheEmptyString@AsciiString@@2V1@A");
#define g_bfmeDefaultESA __identifier("?TheEmptyString@AsciiString@@2V1@A")

class BfmeRecESA
{
public:
	BfmePairESA bfmeRangeESA();

	unsigned char m_bfmeHeadESA[0xb8];
	BfmeStrESA m_bfmeTextESA;
};

class BfmeKeyESA
{
public:
	unsigned char m_bfmeBodyESA[4];
};

class BfmeOwnerESA
{
public:
	BfmeRecESA *bfmeFindESA(BfmeKeyESA *key);
};

class BfmeHostESA
{
public:
	void bfmeGetESA(BfmeStrESA *out, BfmePairESA *range);

	unsigned char m_bfmeHeadESA[0x28];
	BfmeOwnerESA *m_bfmeOwnerESA;
	unsigned char m_bfmeMidESA[4];
	BfmeKeyESA m_bfmeKeyESA;
};

void BfmeHostESA::bfmeGetESA(BfmeStrESA *out, BfmePairESA *range)
{
	BfmeRecESA *rec = m_bfmeOwnerESA->bfmeFindESA(&m_bfmeKeyESA);

	if (rec == 0)
	{
		out->bfmeSetESA(g_bfmeDefaultESA);

		range->m_bfmeAESA = 0;
		range->m_bfmeBESA = 0;
	}

	out->bfmeSetESA(rec->m_bfmeTextESA);

	*range = rec->bfmeRangeESA();
}
