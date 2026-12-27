// cl: /DNDEBUG /MD /EHsc
// GameMessageList dtor, slot 0 of vtable 0x0107D534. Filed as OverchargeBehavior
// module data before, hence the file name.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md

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
};

class GameMessageList : public SubsystemInterface
{
public:
	virtual ~GameMessageList();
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
