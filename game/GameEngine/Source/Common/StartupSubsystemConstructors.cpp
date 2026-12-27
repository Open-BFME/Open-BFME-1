// cl: /DNDEBUG /MD /O2 /EHsc

// Constructors of seven startup subsystems, with the deleting destructors their
// tables emit. Each constructor runs SubsystemInterface's at 0x009A1A30 and
// installs a table whose slots 2, 3 and 6 to 8 are SubsystemInterface's own.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md

class SubsystemInterface
{
public:
	SubsystemInterface();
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

// A pointer its own constructor clears, as the retail store order needs.
class ClearedPointer
{
public:
	ClearedPointer() : m_value(0) {}

private:
	void *m_value;
};

// 0x0006E2B0, vtable 0x01075D24, TheHouseColorSystem
class HouseColorSystem : public SubsystemInterface
{
public:
	HouseColorSystem();
	virtual ~HouseColorSystem();
	virtual void init();
	virtual void reset();
	virtual void update();

private:
	ClearedPointer m_first, m_last;
};

HouseColorSystem::HouseColorSystem() {}

// 0x000A71C0, vtable 0x01080EE0, TheTerrainTypes
class TerrainTypeCollection : public SubsystemInterface
{
public:
	TerrainTypeCollection();
	virtual ~TerrainTypeCollection();
	virtual void init();
	virtual void reset();
	virtual void update();

private:
	void *m_terrainList;
};

TerrainTypeCollection::TerrainTypeCollection() : m_terrainList(0) {}

// 0x0037CC20, vtable 0x010EA8D4, TheEmotionSystem
class EmotionSystem : public SubsystemInterface
{
public:
	EmotionSystem();
	virtual ~EmotionSystem();
	virtual void init();
	virtual void reset();
	virtual void update();

private:
	ClearedPointer m_emotions, m_emotionsEnd, m_emotionsLimit;
	ClearedPointer m_values, m_valuesEnd, m_valuesLimit;
};

EmotionSystem::EmotionSystem() {}

class GameMessage
{
public:
	enum Type;
};

// 0x0008A430, vtable 0x0107D534
class GameMessageList : public SubsystemInterface
{
public:
	GameMessageList();
	virtual ~GameMessageList();
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual void appendMessage(GameMessage *message);
	virtual void insertMessage(GameMessage *message, GameMessage *after);
	virtual void removeMessage(GameMessage *message);
	virtual bool containsMessageOfType(GameMessage::Type type);

protected:
	GameMessage *m_firstMessage, *m_lastMessage;
};

// 0x0008A950, vtable 0x0107D5BC, TheCommandList. Retail runs GameMessageList's
// constructor inline and keeps only the last of the two table stores.
class CommandList : public GameMessageList
{
public:
	CommandList();
	virtual ~CommandList();
	virtual void init();
	virtual void reset();
	virtual void update();
};

inline GameMessageList::GameMessageList()
{
	m_firstMessage = 0;
	m_lastMessage = 0;
}

CommandList::CommandList() {}

// 0x0008A600, vtable 0x0107D574, TheMessageStream
class MessageStream : public GameMessageList
{
public:
	MessageStream();
	virtual ~MessageStream();
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual GameMessage *appendMessage(GameMessage::Type type);
	virtual GameMessage *insertMessage(GameMessage::Type type, GameMessage *after);

private:
	void *m_firstTranslator, *m_lastTranslator;
	unsigned int m_nextTranslatorID;
};

MessageStream::MessageStream()
{
	m_firstTranslator = 0;
	m_lastTranslator = 0;
	m_nextTranslatorID = 1;
}

class AsciiString;
class Player;

// 0x0035F0F0, vtable 0x010E8D28, base of TheVictoryConditions
class VictoryConditionsInterface : public SubsystemInterface
{
public:
	VictoryConditionsInterface();
	virtual ~VictoryConditionsInterface();
	virtual bool hasAchievedVictory(Player *player) = 0;
	virtual bool hasBeenDefeated(Player *player) = 0;
	virtual bool hasSinglePlayerBeenDefeated(Player *player) = 0;
	virtual void cachePlayerPtrs() = 0;
	virtual bool isLocalAlliedVictory() = 0;
	virtual bool isLocalAlliedDefeat() = 0;
	virtual bool isLocalDefeat() = 0;
	virtual bool amIObserver() = 0;
	virtual unsigned int getEndFrame() = 0;
	virtual void rva0035F600(const AsciiString &text, bool first, const AsciiString &second, const AsciiString &third) = 0;
	virtual void hideEndGame() = 0;
	virtual bool isPlayerDefeated(int index) = 0;
	virtual void updateEndGame() = 0;

private:
	int m_victoryConditions;
};

VictoryConditionsInterface::VictoryConditionsInterface()
{
	m_victoryConditions = 0;
}
