// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeFindDO@BfmeMapDO@@QAEPAVBfmeEntryDO@@ABVBFMERetailAsciiString@@@Z=??$_M_find@VAsciiString@@@?$hashtable@URva0046A2D0Value@@VAsciiString@@U?$hash@VAsciiString@@@rts@@URva0046A2D0ExtractKey@@U?$equal_to@VAsciiString@@@_STL@@V?$allocator@URva0046A2D0Value@@@7@@_STL@@ABEPAU?$_Hashtable_node@URva0046A2D0Value@@@1@ABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?bfmeSetDO@BfmeSubDO@@QAEXHHHH@Z=?bfmeGo1043F@BfmeL1043@@QAEXHHHH@Z")
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class BfmeSubDO
{
public:
	void bfmeSetDO(int first, int second, int third, int fourth);
};

class BfmeEntryDO
{
public:
	unsigned char m_bfmeHeadDO[8];
	BfmeSubDO m_bfmeSubDO;
};

class BfmeMapDO
{
public:
	BfmeEntryDO *bfmeFindDO(const AsciiString &name);
};

class BfmeHostDO
{
public:
	void bfmeApplyDO(const char *name, int first, int second, int third, int fourth);

	unsigned char m_bfmeHeadDO[0x30];
	BfmeMapDO m_bfmeMapDO;
};

void BfmeHostDO::bfmeApplyDO(const char *name, int first, int second, int third, int fourth)
{
	if (name == 0)
		return;

	BfmeEntryDO *entry;

	{
		const AsciiString &text = AsciiString(name);

		BfmeMapDO *map = &m_bfmeMapDO;

		entry = map->bfmeFindDO(text);
	}

	if (entry == 0)
		return;

	entry->m_bfmeSubDO.bfmeSetDO(first, second, third, fourth);
}
