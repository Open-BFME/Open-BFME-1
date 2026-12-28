// cl: /DNDEBUG /MD /EHsc
// CommandList dtor, slot 0 of vtable 0x0107D5BC. Filed as DeletionUpdate module
// data before, hence the file name.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md
// Walk list at +0x08 (next +0x04), delete, zero head and +0x0c, base dtor.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?appendMessage@GameMessageList@@UAEXPAVGameMessage@@@Z")() throw(...);
extern "C" void __identifier("?containsMessageOfType@GameMessageList@@UAE_NW4Type@GameMessage@@@Z")() throw(...);
extern "C" void __identifier("?init@CommandList@@UAEXXZ")() throw(...);
extern "C" void __identifier("?init@GameMessageList@@UAEXXZ")() throw(...);
extern "C" void __identifier("?insertMessage@GameMessageList@@UAEXPAVGameMessage@@0@Z")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?removeMessage@GameMessageList@@UAEXPAVGameMessage@@@Z")() throw(...);
extern "C" void __identifier("?reset@CommandList@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@GameMessageList@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@CommandList@@UAEXXZ")() throw(...);
extern "C" void __identifier("?update@GameMessageList@@UAEXXZ")() throw(...);

class GameMessage
{
public:
	virtual ~GameMessage();
	GameMessage *m_next; // +0x04
};

class GameMessageList
{
public:
	virtual ~GameMessageList();
	unsigned int m_04;
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, GameMessageList, "?init@GameMessageList@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, GameMessageList, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, GameMessageList, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, GameMessageList, "?reset@GameMessageList@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, GameMessageList, "?update@GameMessageList@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, GameMessageList, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, GameMessageList, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, GameMessageList, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, GameMessageList, "?appendMessage@GameMessageList@@UAEXPAVGameMessage@@@Z" )
	BFME_TABLE_SLOT( tableSlot10, GameMessageList, "?insertMessage@GameMessageList@@UAEXPAVGameMessage@@0@Z" )
	BFME_TABLE_SLOT( tableSlot11, GameMessageList, "?removeMessage@GameMessageList@@UAEXPAVGameMessage@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, GameMessageList, "?containsMessageOfType@GameMessageList@@UAE_NW4Type@GameMessage@@@Z" )
};

class CommandList : public GameMessageList
{
public:
	virtual ~CommandList();
private:
	GameMessage *m_head; // +0x08
	unsigned int m_0c; // +0x0c zeroed after walk
public:
	BFME_TABLE_SLOT( tableSlot01, GameMessageList, "?init@CommandList@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, GameMessageList, "?reset@CommandList@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, GameMessageList, "?update@CommandList@@UAEXXZ" )
};

// ??1CommandList@@UAE@XZ
CommandList::~CommandList()
{
	GameMessage *p = m_head;
	while (p)
	{
		GameMessage *next = p->m_next;
		delete p;
		p = next;
	}
	m_head = 0;
	m_0c = 0;
}
