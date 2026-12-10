// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeApplyEQW@BfmeSubEQW@@QAEXPAVBfmeThingEQW@@H@Z=?j_00022bba@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeDoEQW@BfmeModuleEQW@@QAEXXZ=?j_0000e8db@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeFindEQW@BfmeThingEQW@@QAEPAVBfmeModuleEQW@@H@Z=?j_0002ae23@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeNameToKeyEQW@NameKeyGenerator@@QAEHPBD@Z=?j_0003add7@@YAXXZ")
class NameKeyGenerator
{
public:
	int bfmeNameToKeyEQW(const char *name);
};

// Retail 0x012ED600: the name-key generator singleton, defined once as
// TheNameKeyGenerator in NameKeyGenerator.cpp.
extern NameKeyGenerator *TheNameKeyGenerator;

class BfmeModuleEQW
{
public:
	void bfmeDoEQW();
};

class BfmeThingEQW
{
public:
	BfmeModuleEQW *bfmeFindEQW(int key);
};

class BfmeSubEQW
{
public:
	char bfmeCheckEQW();
	void bfmeApplyEQW(BfmeThingEQW *thing, int mode);
};

// Retail ILT 0x00011F77 (body 0x0042DAA0) proves the predicate checked here
// is FXList::bfmeIsBlocked; the receiver is respelled at the call site.
class FXList
{
public:
	bool bfmeIsBlocked();
};

class BfmeOwnerEQW
{
public:
	unsigned char m_bfmeHeadEQW[0x78];
	BfmeSubEQW *m_bfmeSubEQW;
	unsigned char m_bfmeMidEQW[4];
	unsigned char m_bfmeFlagsEQW;
};

class BfmeHostEQW
{
public:
	void bfmeGoEQW(BfmeThingEQW *thing);

	unsigned char m_bfmeHeadEQW[4];
	BfmeOwnerEQW *m_moduleData;
};

void BfmeHostEQW::bfmeGoEQW(BfmeThingEQW *thing)
{
	BfmeOwnerEQW *owner = m_moduleData;
	BfmeSubEQW *sub = owner->m_bfmeSubEQW;

	if (sub != 0 && !((FXList *)sub)->bfmeIsBlocked())
		sub->bfmeApplyEQW(thing, 0);

	if ((owner->m_bfmeFlagsEQW & 0x40) != 0)
	{
		static int detachableRiderUpdateKey =
			TheNameKeyGenerator->bfmeNameToKeyEQW("DetachableRiderUpdate");

		BfmeModuleEQW *mod = thing->bfmeFindEQW(detachableRiderUpdateKey);

		if (mod != 0)
			mod->bfmeDoEQW();
	}
}
