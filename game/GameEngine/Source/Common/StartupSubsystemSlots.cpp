// cl: /DNDEBUG /MD /O2 /EHsc

// init, reset and update of the subsystems GameEngine::init builds in
// place. The vtable each one installs holds these bodies in slots 1, 4 and 5,
// where SubsystemInterface declares the three. The classes keep the names
// GameEngineInit.cpp uses; only the slots defined here are declared.

class Rva0036B6B0OwnedPointerCollection { public: void clearOwnedRecords(); };
void bfmeGo1016T(void);

#define STARTUP_SUBSYSTEM( NAME )                                          \
	class NAME                                                             \
	{                                                                      \
	public:                                                                \
		virtual void init();                                                \
		virtual void reset();                                               \
		virtual void update();                                              \
	};

STARTUP_SUBSYSTEM( Rva01075FC4Subsystem )	// ThePlayerAITypeSet
STARTUP_SUBSYSTEM( Rva01075F6CSubsystem )	// TheAttributeModifierStore
STARTUP_SUBSYSTEM( HouseColorSystem )	// TheHouseColorSystem

void Rva01075FC4Subsystem::init() {}
void Rva01075FC4Subsystem::reset() {}
void Rva01075FC4Subsystem::update() {}

void Rva01075F6CSubsystem::init()
{
	reinterpret_cast<Rva0036B6B0OwnedPointerCollection *>(this)->clearOwnedRecords();
}
void Rva01075F6CSubsystem::reset() {}
void Rva01075F6CSubsystem::update() {}

void HouseColorSystem::init()
{
	bfmeGo1016T();
}
void HouseColorSystem::reset() {}
void HouseColorSystem::update() {}

STARTUP_SUBSYSTEM( MessageStream )	// TheMessageStream
STARTUP_SUBSYSTEM( GameMessageList )	// base of MessageStream and CommandList

void MessageStream::init() {}
void MessageStream::reset() {}
void MessageStream::update() {}

void GameMessageList::init() {}
void GameMessageList::reset() {}
void GameMessageList::update() {}

class GameMessage
{
public:
	virtual void *deletingDestructor( int flags );

	GameMessage *m_next;
};

class CommandList	// TheCommandList
{
public:
	virtual void init();
	virtual void reset();
	virtual void update();

private:
	void *m_name;
	GameMessage *m_firstMessage;	// +0x08
	GameMessage *m_lastMessage;
};

void CommandList::init() {}

void CommandList::reset()
{
	GameMessage *message = m_firstMessage;
	while (message != 0)
	{
		GameMessage *next = message->m_next;
		message->deletingDestructor(1);
		message = next;
	}
	m_firstMessage = 0;
	m_lastMessage = 0;
}

void CommandList::update() {}

class EmotionNugget;

class EmotionSystem	// TheEmotionSystem
{
public:
	virtual void init();
	virtual void reset();
	virtual void update();

private:
	void eraseValues()
	{
		EmotionNugget **from = m_valuesEnd;
		EmotionNugget **to = m_values;
		for (int count = m_valuesEnd - from; count > 0; --count)
		{
			*to = *from;
			++from;
			++to;
		}
		m_valuesEnd = to;
	}

	void *m_name;
	void *m_emotions, *m_emotionsEnd, *m_emotionsLimit;
	EmotionNugget **m_values, **m_valuesEnd, **m_valuesLimit;	// +0x14
};

void EmotionSystem::init()
{
	eraseValues();
}

void EmotionSystem::reset()
{
	eraseValues();
}
