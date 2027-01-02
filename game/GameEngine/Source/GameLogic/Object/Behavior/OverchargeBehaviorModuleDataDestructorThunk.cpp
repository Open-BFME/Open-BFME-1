// cl: /DNDEBUG /MD /EHsc
// GameMessageList dtor, slot 0 of vtable 0x0107D534. Filed as OverchargeBehavior
// module data before, hence the file name.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md

#include "../../../../Include/Common/ScalarTypes/Bool.h"
#include "../../../../../Libraries/Source/subsystem/SubsystemInterface.h"

class GameMessage
{
public:
	enum Type;
	virtual ~GameMessage();
	GameMessage *m_next; // +0x04
	unsigned char m_pad[4];
	unsigned int m_list; // +0x0c cleared before delete
};

class GameMessageList : public SubsystemInterface
{
public:
	virtual ~GameMessageList();
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual void appendMessage(GameMessage *message);
	virtual void insertMessage(GameMessage *message, GameMessage *after);
	virtual void removeMessage(GameMessage *message);
	virtual bool containsMessageOfType(GameMessage::Type type);
private:
	GameMessage *m_head; // +0x08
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
