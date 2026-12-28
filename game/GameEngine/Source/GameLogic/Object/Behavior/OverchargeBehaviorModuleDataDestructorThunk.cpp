// cl: /DNDEBUG /MD /EHsc
// GameMessageList dtor, slot 0 of vtable 0x0107D534. Filed as OverchargeBehavior
// module data before, hence the file name.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?init@GameMessageList@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?reset@GameMessageList@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?update@GameMessageList@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?appendMessage@GameMessageList@@UAEXPAVGameMessage@@@Z" )() throw( ... );
extern "C" void __identifier( "?insertMessage@GameMessageList@@UAEXPAVGameMessage@@0@Z" )() throw( ... );
extern "C" void __identifier( "?removeMessage@GameMessageList@@UAEXPAVGameMessage@@@Z" )() throw( ... );
extern "C" void __identifier( "?containsMessageOfType@GameMessageList@@UAE_NW4Type@GameMessage@@@Z" )() throw( ... );

class GameMessage
{
public:
	virtual ~GameMessage();
	GameMessage *m_next; // +0x04
	unsigned char m_pad[4];
	unsigned int m_list; // +0x0c cleared before delete
};

// Base dtor call lands on 0x009A1A40, matched ??1SubsystemInterface@@UAE@XZ
// (SubsystemInterface.cpp), per callees.py on this body.
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	unsigned int m_name; // AsciiString handle
public:
	BFME_TABLE_BASE
	virtual void subsystemInterfaceSlot01() = 0;
	virtual void subsystemInterfaceSlot02() = 0;
	virtual void subsystemInterfaceSlot03() = 0;
	virtual void subsystemInterfaceSlot04() = 0;
	virtual void subsystemInterfaceSlot05() = 0;
	virtual void subsystemInterfaceSlot06() = 0;
	virtual void subsystemInterfaceSlot07() = 0;
	virtual void subsystemInterfaceSlot08() = 0;
	virtual void subsystemInterfaceSlot09() = 0;
	virtual void subsystemInterfaceSlot10() = 0;
	virtual void subsystemInterfaceSlot11() = 0;
	virtual void subsystemInterfaceSlot12() = 0;
};

class GameMessageList : public SubsystemInterface
{
public:
	virtual ~GameMessageList();
private:
	GameMessage *m_head; // +0x08
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot01, SubsystemInterface, "?init@GameMessageList@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot04, SubsystemInterface, "?reset@GameMessageList@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot05, SubsystemInterface, "?update@GameMessageList@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot09, SubsystemInterface, "?appendMessage@GameMessageList@@UAEXPAVGameMessage@@@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot10, SubsystemInterface, "?insertMessage@GameMessageList@@UAEXPAVGameMessage@@0@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot11, SubsystemInterface, "?removeMessage@GameMessageList@@UAEXPAVGameMessage@@@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot12, SubsystemInterface, "?containsMessageOfType@GameMessageList@@UAE_NW4Type@GameMessage@@@Z" )
};

// ??1GameMessageList@@UAE@XZ
GameMessageList::~GameMessageList()
{
	GameMessage *p = m_head;
	while (p)
	{
		GameMessage *next = p->m_next;
		p->m_list = 0;
		delete p;
		p = next;
	}
}
