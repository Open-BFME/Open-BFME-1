// ??0SkirmishBattleHonors@@QAE@VUnicodeString@@@Z
// Retail 0x0009E130, 534 bytes; identity is proven by vtable 0x01080460,
// matched dtor 0x0009C1E0, and the callers recorded in the live brief.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_NO_EXCEPTIONS /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Igame/Libraries/Source/WWVegas/WWLib

#define _STLP_NO_EXCEPTIONS 1

#include "ascii_string.h"
#include "unicode_string.h"

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z")() throw(...);
extern "C" void __identifier("?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z")() throw(...);
extern "C" void __identifier("?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z")() throw(...);
extern "C" void __identifier("?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z")() throw(...);

// Retail inlines ~UnicodeString: temporaries are released by a direct call to
// StringBase<unsigned short>::releaseBuffer (0x008881D0), not the ??1UnicodeString stub.
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

// unicode_string.h declares the exported static member, so the retail body's
// empty-name compare reads the real object and no stand-in global is needed.

#include "../../Include/Common/ScalarTypes.h"



#define TRUE 1

// The UserPreferences setBool call takes the native AsciiString by value.
// Its canonical inline const-char constructor produces the retail call shape.

class UserPreferences
{
public:
	UserPreferences(void);
	virtual ~UserPreferences(void);
	// Vtable 0x01080460 holds load(UnicodeString) at +0x04, load(AsciiString) at +0x08 and
	// write at +0x0C; MSVC lays adjacent overloads out in reverse order.
	virtual Bool load(AsciiString filename);
	virtual Bool load(const UnicodeString &filename);
	virtual Bool write(void);
	void setAsciiString(AsciiString key, AsciiString value);
	void setBool(AsciiString key, Bool value);

private:
	unsigned char m_bfmeBody[0x10];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot04, UserPreferences, "?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, UserPreferences, "?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, UserPreferences, "?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z" )
	BFME_TABLE_SLOT( tableSlot07, UserPreferences, "?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z" )
};

class GameSlot
{
public:
	GameSlot(void);
	~GameSlot(void);

private:
	unsigned char m_storage[0x44];
};

class GameInfo
{
public:
	GameInfo(void);
	virtual ~GameInfo(void);
	void setSlotPointer(Int index, GameSlot *slot);
	GameSlot *getSlot(Int slot);

private:
	unsigned char m_storage[0x54];
};

class Snapshot
{
public:
	virtual ~Snapshot(void);
};

class Rva00003409Open2SlotOwner : public GameInfo, public Snapshot
{
public:
	Rva00003409Open2SlotOwner(void);
	virtual ~Rva00003409Open2SlotOwner(void);

private:
	virtual void crc(void *);
	virtual void xfer(void *);
	virtual void loadPostProcess(void);
	GameSlot m_slots[8];
};

// The native UnicodeString facade declares its copy constructor out of line.
// Retail's by-value GameSlot::setName argument instead inlines a one-word
// forwarding view; the base copy and destructor target the matched wide
// StringBase bodies. This adapter changes only the caller's scheduling.
class BfmeUnicodeStringBaseCopyView0009E130
{
protected:
	BfmeUnicodeStringBaseCopyView0009E130(const BfmeUnicodeStringBaseCopyView0009E130 &other);
	~BfmeUnicodeStringBaseCopyView0009E130();
private:
	void *m_data;
};

class BfmeUnicodeStringArgumentView0009E130 : private BfmeUnicodeStringBaseCopyView0009E130
{
public:
	BfmeUnicodeStringArgumentView0009E130(const UnicodeString &other)
		: BfmeUnicodeStringBaseCopyView0009E130(
			*(const BfmeUnicodeStringBaseCopyView0009E130 *)&other) {}
	~BfmeUnicodeStringArgumentView0009E130() {}
};

class Rva0000F150GameSlot
{
public:
	void setName(BfmeUnicodeStringArgumentView0009E130 name);
};

class Rva004D8EE0
{
public:
	Rva004D8EE0(void);

private:
	Int m_values[10];
};

class Rva0000BAD7Owner
{
public:
	AsciiString getSlotList(void);
};

class SkirmishBattleHonors : public UserPreferences
{
public:
	SkirmishBattleHonors(UnicodeString userName);
	// Retail 0x0009C1E0 stores the vtable 0x01080460 before it jumps to ~UserPreferences,
	// which only a user-written empty destructor does.
	virtual ~SkirmishBattleHonors(void) {}
	virtual Bool write(void);

private:
	Rva004D8EE0 m_values;
};

extern AsciiString GameInfoToAsciiString(const GameInfo *game, Bool includeSlots);
extern Bool ParseAsciiStringToGameInfo(GameInfo *game, AsciiString options,
	Bool includeSlots);

#pragma comment(linker, "/alternatename:?compare@UnicodeString@@QBEHABV1@@Z=?j_000226ec@@YAXXZ")
#pragma comment(linker, "/alternatename:??0UserPreferences@@QAE@XZ=?j_0004b19b@@YAXXZ")
#pragma comment(linker, "/alternatename:??0Rva00003409Open2SlotOwner@@QAE@XZ=??0SkirmishGameInfo@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1Rva00003409Open2SlotOwner@@UAE@XZ=??1BfmeOwnerBZ@@QAE@XZ")
#pragma comment(linker, "/alternatename:?setName@Rva0000F150GameSlot@@QAEXVBfmeUnicodeStringArgumentView0009E130@@@Z=?setName@GameSlot@@QAEXVUnicodeString@@@Z")
#pragma comment(linker, "/alternatename:??0BfmeUnicodeStringBaseCopyView0009E130@@IAE@ABV0@@Z=??0?$StringBase@G@@AAE@ABV0@@Z")
#pragma comment(linker, "/alternatename:??1BfmeUnicodeStringBaseCopyView0009E130@@IAE@XZ=??1?$StringBase@G@@AAE@XZ")
#pragma comment(linker, "/alternatename:?getSlotList@Rva0000BAD7Owner@@QAE?AVAsciiString@@XZ=?getSlotList@SkirmishPreferences@@QAE?AVAsciiString@@XZ")

SkirmishBattleHonors::SkirmishBattleHonors(UnicodeString userName)
{
	if (userName.compare(UnicodeString::TheEmptyString) != 0)
	{
		BfmeUnicodeStringArgumentView0009E130 filename(userName);
		// The facade omits concat(text, length); retail calls StringBase's
		// underlying native overload directly.
		((StringBase<unsigned short> *)&filename)->concat(
			(const unsigned short *)L"SkirmishStats.ini",
			(Int)wcslen(L"SkirmishStats.ini"));
		if (!UserPreferences::load(*(const UnicodeString *)&filename))
		{
			AsciiString asciiFilename;
			asciiFilename.translate(userName);
			((StringBase<char> *)&asciiFilename)->concat(
				"SkirmishStats.ini", 0x11);
			if (UserPreferences::load(asciiFilename))
			{
				Rva00003409Open2SlotOwner gameInfo;
				GameInfo *game = (GameInfo *)&gameInfo;
				ParseAsciiStringToGameInfo(&gameInfo,
					((Rva0000BAD7Owner *)this)->getSlotList(), TRUE);
				Rva0000F150GameSlot *slot =
					(Rva0000F150GameSlot *)game->getSlot(0);
				slot->setName(BfmeUnicodeStringArgumentView0009E130(userName));
				UserPreferences::setAsciiString(
					AsciiString("SlotList"),
					GameInfoToAsciiString(&gameInfo, TRUE));
			}
			UserPreferences::load(*(const UnicodeString *)&filename);
		}
		UserPreferences::setBool(AsciiString("UseMapListTooltips"), TRUE);
	}
}
