// cl: /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5 conversions.

#include "ascii_string.h"
#include "../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?loadPostProcess@Script@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva00352C10Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?run@Rva00350EF0@@QAEXPAVGen00350EF0Arg@@@Z")() throw(...);

class BfmeSinkVUQ
{
public:
	virtual void bfmeSlot0VUQ(int flags);
};

class BfmeBaseVUQ
{
public:
	BFME_TABLE_BASE
	virtual ~BfmeBaseVUQ() { }
	virtual void snapshot1() = 0;
	virtual void snapshot2() = 0;
	virtual void snapshot3() = 0;
};

class Script : public BfmeBaseVUQ
{
public:
	virtual ~Script();
	BFME_TABLE_SLOT( snapshot1, BfmeBaseVUQ, "?loadPostProcess@Script@@MAEXXZ" )
	BFME_TABLE_SLOT( snapshot2, BfmeBaseVUQ, "?name@Rva00352C10Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( snapshot3, BfmeBaseVUQ, "?run@Rva00350EF0@@QAEXPAVGen00350EF0Arg@@@Z" )
	AsciiString m_bfme04;
	AsciiString m_bfme08;
	AsciiString m_bfme0c;
	char m_bfmePad10[0xc];
	BfmeSinkVUQ *m_condition;
	BfmeSinkVUQ *m_action;
	BfmeSinkVUQ *m_actionFalse;
	char m_bfmePad28[8];
	AsciiString m_bfme30;
};

Script::~Script()
{
	BfmeSinkVUQ *first = m_condition;
	BfmeSinkVUQ *second;
	BfmeSinkVUQ *third;

	if (first != 0)
		first->bfmeSlot0VUQ(1);

	second = m_action;

	if (second != 0)
		second->bfmeSlot0VUQ(1);

	third = m_actionFalse;

	if (third != 0)
		third->bfmeSlot0VUQ(1);
}
