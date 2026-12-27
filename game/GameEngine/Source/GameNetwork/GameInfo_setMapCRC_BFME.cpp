// stlport
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

// BFME layout reconstruction for GameInfo::setMapCRC at 0x00621A20.
// The BFME map cache is a hand-rolled tree, not Zero Hour's std::map.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
// Retail's AsciiString derives from StringBase<char>: its own copy ctor is the
// forwarder at 0x0005EE50 and it holds nothing of its own, so a caller that
// copies a string encodes the base body at 0x00887B60 directly. The delegation
// has to be visible here for this TU to encode the same call.
template <typename T>
class StringBase
{
	friend class AsciiString;

private:
	StringBase(const StringBase<T> &src);

	struct Header
	{
		int ref_count;
		unsigned short length;
		unsigned short capacity;
		T data[1];
	};

	Header *m_data;
private:
	void releaseBuffer(void);

public:
	// ?toLower@AsciiString@@QAEXXZ is only the pin at 0x00887DA0, which is
	// StringBase<char>::toLower's own matched 229 B body
	// (game/Libraries/Source/string/StringBaseCaseOps.cpp). The member belongs to
	// the base, so a TU that declares it on AsciiString makes its call site and
	// any local copy collide with a name retail does not have.
	void toLower();
};

class AsciiString : public StringBase<char>
{
public:
	// Retail inlines this forwarder, so the call site encodes
	// StringBase<char>'s copy ctor at 0x00887B60 directly.
	AsciiString(const AsciiString &other) : StringBase<char>(other) {}
	~AsciiString() { releaseBuffer(); }
};

struct MapCacheNode
{
	unsigned char m_prefix[0x40];
	unsigned int m_CRC;
};

extern "C" void __identifier("??$_M_find@VAsciiString@@@?$_Rb_tree@VAsciiString@@URva000773E0Value@@URva000773E0KeyOfValue@@U?$less@VAsciiString@@@_STL@@V?$allocator@URva000773E0Value@@@5@@_STL@@ABEPAU?$_Rb_tree_node@URva000773E0Value@@@1@ABVAsciiString@@@Z")() throw(...);
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/MapUtil.h
class MapCache
{
public:
	__forceinline MapCacheNode *bfmeFind(const AsciiString &mapName)
	{
		union { void (*symbol)(); MapCacheNode * (MapCache::*member)(const AsciiString &); } call;
		call.symbol = &__identifier("??$_M_find@VAsciiString@@@?$_Rb_tree@VAsciiString@@URva000773E0Value@@URva000773E0KeyOfValue@@U?$less@VAsciiString@@@_STL@@V?$allocator@URva000773E0Value@@@5@@_STL@@ABEPAU?$_Rb_tree_node@URva000773E0Value@@@1@ABVAsciiString@@@Z");
		return (this->*call.member)(mapName);
	}

	MapCacheNode *m_head;
};

extern MapCache *TheMapCache;

// symbols.csv pins MapCache::bfmeFind's spelling to 0x000263D7, the rowed
// five-byte incremental-link thunk ?j_000263d7 (target 0x004773E0) the retail
// tree lookup is called through; the call site keeps retail's target.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameInfo.h
class GameSlot
{
public:
	virtual void reset();

		// GameSlot::setMapAvailability is a rowed body elsewhere; this private view
	// only needs it inlined into setMapCRC, so it keeps a TU-unique spelling.
	void setMapAvailabilityLocal(bool hasMap)
	{
		if (m_state == 5)
			m_hasMap = hasMap;
	}

private:
	int m_state;
	bool m_isAccepted;
	bool m_hasMap;
};

class GameInfo
{
public:
	virtual int bfmeSlot0();
	virtual int bfmeSlot1();
	virtual void reset();
	virtual void startGame(int gameID);
	virtual bool amIHost() const;
	virtual int getLocalSlotNum() const;

	GameSlot *getSlot(int slotNum);
	void setMapCRC(unsigned int mapCRC);
	void setMapSize(unsigned int mapSize);

private:
	int m_preorderMask;
	int m_crcInterval;
	bool m_inGame;
	bool m_inProgress;
	bool m_surrendered;
	char m_pad0f;
	int m_gameID;
	GameSlot *m_slot[8];
	unsigned int m_localIP;
	int m_bfmeExtra38;
	AsciiString m_mapName;
	unsigned int m_mapCRC;
	unsigned int m_mapSize;
};

void GameInfo::setMapCRC(unsigned int mapCRC)
{
	m_mapCRC = mapCRC;
	if (!TheMapCache)
		return;

	if (m_inGame && getLocalSlotNum() >= 0)
	{
		AsciiString lowerMap = m_mapName;
		lowerMap.toLower();
		MapCache *cache = TheMapCache;
		MapCacheNode *it = cache->bfmeFind(lowerMap);
		if (it == cache->m_head)
		{
			getSlot(getLocalSlotNum())->setMapAvailabilityLocal(false);
		}
		else if (m_mapCRC != it->m_CRC)
		{
			getSlot(getLocalSlotNum())->setMapAvailabilityLocal(false);
		}
		else
		{
			getSlot(getLocalSlotNum())->setMapAvailabilityLocal(true);
		}
	}
}

void GameInfo::setMapSize(unsigned int mapSize)
{
	m_mapSize = mapSize;
	if (!TheMapCache)
		return;

	if (m_inGame && getLocalSlotNum() >= 0)
	{
		AsciiString lowerMap = m_mapName;
		lowerMap.toLower();
		MapCache *cache = TheMapCache;
		MapCacheNode *it = cache->bfmeFind(lowerMap);
		if (it == cache->m_head)
		{
			getSlot(getLocalSlotNum())->setMapAvailabilityLocal(false);
		}
		else if (m_mapCRC != it->m_CRC)
		{
			getSlot(getLocalSlotNum())->setMapAvailabilityLocal(false);
		}
		else
		{
			getSlot(getLocalSlotNum())->setMapAvailabilityLocal(true);
		}
	}
}
