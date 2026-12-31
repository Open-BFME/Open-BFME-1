// cl: /DNDEBUG /MD /EHsc
// CommandList dtor, slot 0 of vtable 0x0107D5BC. Filed as DeletionUpdate module
// data before, hence the file name.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md
// Walk list at +0x08 (next +0x04), delete, zero head and +0x0c, base dtor.

class GameMessage
{
public:
	enum Type;
	virtual ~GameMessage();
	GameMessage *m_next; // +0x04
};

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual bool loadIniFilesFromLegend();
	virtual void postProcessLoad();
	virtual void reset() = 0;
	virtual void update() = 0;
	virtual bool rva00067940(int arg);
	virtual void unidentifiedSlot07();
	virtual void unidentifiedSlot08(int arg);

private:
	void *m_name;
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
};

class CommandList : public GameMessageList
{
public:
	virtual ~CommandList();
	virtual void init();
	virtual void reset();
	virtual void update();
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
