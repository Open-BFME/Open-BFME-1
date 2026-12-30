// cl: /O2 /Ob0

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GApplyRandomForceNugget@@MAEPAXI@Z")() throw(...);

// Retail 0x010EC764 slot 0 -> 0x003A6FC0 (??_GApplyRandomForceNugget@@MAEPAXI@Z).
class Rva003A6F70
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( dummy, Rva003A6F70, "??_GApplyRandomForceNugget@@MAEPAXI@Z" )
	int m_04, m_08, m_0C, m_10, m_14, m_18;
	char m_1C;
	Rva003A6F70(const Rva003A6F70 &o);
};

Rva003A6F70::Rva003A6F70(const Rva003A6F70 &o)
{
	m_04 = o.m_04;
	m_08 = o.m_08;
	m_0C = o.m_0C;
	m_10 = o.m_10;
	m_14 = o.m_14;
	m_18 = o.m_18;
	m_1C = o.m_1C;
}
