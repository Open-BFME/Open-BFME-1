// cl: /O2 /Ob1 /GF /Gy /MD /EHsc /GR /DNDEBUG /DWIN32 /D_WINDOWS

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?W3DGameWinDefaultDraw0078D410@Rva0078D410Delegate@@UAEXPAVGameWindow@@PAVWinInstanceData@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeAdjust@Gen_0078D130@@QAEXHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1042E@BfmeC1042@@QAEXPAUBfmeR1042@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1028E@BfmeE1028@@QAEXPAUBfmeQ1028@@@Z" )() throw( ... );
extern "C" void __identifier( "??_GRva0078CFB0SentenceHolder@@UAEPAXI@Z" )() throw( ... );

class Gen0078D1C0Base
{
public:
	~Gen0078D1C0Base();
};

class Gen0078D1C0Registry
{
public:
	Gen0078D1C0Registry();
	virtual ~Gen0078D1C0Registry();

private:
	char m_unreconstructed[ 0xC8 ];
};

class Gen0078D1C0 : public Gen0078D1C0Base
{
public:
	Gen0078D1C0();
	virtual ~Gen0078D1C0();

private:
	Gen0078D1C0Registry m_registry;
	int m_first;
	int m_second;
	unsigned int m_color;
	bool m_firstFlag;
	bool m_secondFlag;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( gen0078D1C0Slot01, Gen0078D1C0, "?W3DGameWinDefaultDraw0078D410@Rva0078D410Delegate@@UAEXPAVGameWindow@@PAVWinInstanceData@@@Z" )
	BFME_TABLE_SLOT( gen0078D1C0Slot02, Gen0078D1C0, "?bfmeAdjust@Gen_0078D130@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( gen0078D1C0Slot03, Gen0078D1C0, "?bfmeGo1042E@BfmeC1042@@QAEXPAUBfmeR1042@@@Z" )
	BFME_TABLE_SLOT( gen0078D1C0Slot04, Gen0078D1C0, "?bfmeGo1028E@BfmeE1028@@QAEXPAUBfmeQ1028@@@Z" )
	BFME_TABLE_SLOT( gen0078D1C0Slot05, Gen0078D1C0, "??_GRva0078CFB0SentenceHolder@@UAEPAXI@Z" )
};

Gen0078D1C0::Gen0078D1C0()
{
	m_second = 0;
	m_first = 0;
	m_firstFlag = false;
	m_secondFlag = false;
	m_color = 0x00FFFFFF;
}
