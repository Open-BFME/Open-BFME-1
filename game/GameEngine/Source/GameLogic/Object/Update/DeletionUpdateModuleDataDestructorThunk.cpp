// cl: /DNDEBUG /MD /EHsc
// CommandList dtor, slot 0 of vtable 0x0107D5BC. Filed as DeletionUpdate module
// data before, hence the file name.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md
// Walk list at +0x08 (next +0x04), delete, zero head and +0x0c, base dtor.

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
};

class CommandList : public GameMessageList
{
public:
	virtual ~CommandList();
private:
	GameMessage *m_head; // +0x08
	unsigned int m_0c; // +0x0c zeroed after walk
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
