// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Retail 0x0062CCE0, 551 bytes: populateBuddyGames, called by
// RefreshGameListBox. Zero Hour's body; the unicode comparison is inlined.
#include <map>
#include <set>

extern const unsigned short BFMEEmptyUnicodeString;

template <typename T> struct StringInlineData
{
	int m_refCount;
	unsigned short m_length;
	unsigned short m_max;
	T m_text[1];
};

template <typename T> class StringBase
{
	friend class UnicodeString;

private:
	StringBase() : m_data(0) {}
	StringBase(const StringBase<T> &other);
	void releaseBuffer();
	~StringBase() { releaseBuffer(); }
	StringInlineData<T> *m_data;
};

class UnicodeString : private StringBase<unsigned short>
{
public:
	UnicodeString(const UnicodeString &other) : StringBase<unsigned short>(other) {}
	~UnicodeString() {}

	int getLength() const { return m_data ? m_data->m_length : 0; }
	const unsigned short *str() const { return m_data ? m_data->m_text : &BFMEEmptyUnicodeString; }
	__declspec(dllimport) __forceinline int compare(const UnicodeString &that) const
	{
		int thatLen = that.getLength();
		const unsigned short *thatText = that.str();
		int thisLen = getLength();
		const unsigned short *thisText = str();
		int result = compareText(thisText, thatText, thisLen < thatLen ? thisLen : thatLen);
		return result != 0 ? result : thisLen - thatLen;
	}

private:
	static __forceinline int compareText(const unsigned short *a, const unsigned short *b, int count)
	{
		for (; count > 0; ++a, ++b, --count)
		{
			if (*a != *b)
				{ int y = *b; return *a - y; }
		}
		return 0;
	}
};

__forceinline bool operator==(const UnicodeString &a, const UnicodeString &b)
{
	return a.compare(b) == 0;
}

enum GPEnum
{
	GP_STAGING = 3
};

class BuddyInfo
{
public:
	BuddyInfo(const BuddyInfo &);
	~BuddyInfo();
	int m_id;
	void *m_name;
	void *m_email;
	void *m_countryCode;
	GPEnum m_status;
	void *m_statusString;
	UnicodeString m_locationString;
};

class GameSlot
{
public:
	UnicodeString getName() const;
};
class GameSpyGameSlot : public GameSlot
{
};
class GameSpyStagingRoom
{
public:
	void cleanUpSlotPointers();
	GameSpyGameSlot *getGameSpySlot(int index);
};

typedef std::map<int, BuddyInfo> BuddyInfoMap;
typedef std::map<int, GameSpyStagingRoom *> StagingRoomMap;
typedef std::set<GameSpyStagingRoom *> BuddyGameSet;

class GameSpyInfoInterface
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4C();
	virtual void slot50();
	virtual BuddyInfoMap *getBuddyMap();
	virtual void slot58();
	virtual void slot5C();
	virtual void slot60();
	virtual void slot64();
	virtual void slot68();
	virtual void slot6C();
	virtual void slot70();
	virtual void slot74();
	virtual void slot78();
	virtual void slot7C();
	virtual void slot80();
	virtual void slot84();
	virtual void slot88();
	virtual void slot8C();
	virtual void slot90();
	virtual void slot94();
	virtual StagingRoomMap *getStagingRoomList();
};

extern GameSpyInfoInterface *TheGameSpyInfo;
extern BuddyGameSet *theBuddyGames;

void populateBuddyGames()
{
	BuddyInfoMap *m = TheGameSpyInfo->getBuddyMap();
	theBuddyGames = new BuddyGameSet;
	if (!m)
		return;
	for (BuddyInfoMap::const_iterator bit = m->begin(); bit != m->end(); ++bit)
	{
		BuddyInfo info = bit->second;
		if (info.m_status == GP_STAGING)
		{
			StagingRoomMap *srm = TheGameSpyInfo->getStagingRoomList();
			for (StagingRoomMap::iterator srmIt = srm->begin(); srmIt != srm->end(); ++srmIt)
			{
				GameSpyStagingRoom *game = srmIt->second;
				game->cleanUpSlotPointers();
				const GameSpyGameSlot *slot = game->getGameSpySlot(0);
				if (slot && slot->getName() == info.m_locationString)
				{
					theBuddyGames->insert(game);
					break;
				}
			}
		}
	}
}
