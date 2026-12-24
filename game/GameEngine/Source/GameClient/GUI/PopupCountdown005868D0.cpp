// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /D_STLP_USE_STATIC_LIB
// stlport
// Retail RVA 0x005868D0, 642 bytes: countdown-driven APT popup update.
// Address-derived identity: selector zero in table VA 0x0110B9DC reaches this
// body through ILT 0x000162E3; the body consumes one stack pointer and ret 4.
// The pointed record and Command005868D0 are offset-only retail views, not
// assertions about the owning class or the semantic meaning of its fields.
//
// Private helper RVA 0x005867D0 is defined here because the caller supplies
// its output in ESI plus three stack arguments. MSVC 7.1 reproduces that ABI
// from the static C++ definition. Both the 185-byte helper and this caller
// were independently byte-compared. The helper's existing dump row remains
// owned by its separate lane; its typed pin is this caller's dependency.
#include "ascii_string.h"
#include "unicode_string.h"
#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <vector>
#include <map>
#include <algorithm>
template<> inline bool StringBase<char>::isEmpty() const { return !m_data || m_data->length==0; }
template<> inline bool StringBase<unsigned short>::isEmpty() const { return !m_data || m_data->length==0; }
template<> inline void StringBase<unsigned short>::swap(StringBase<unsigned short>& other) { Header* p=m_data; m_data=other.m_data; other.m_data=p; }
inline UnicodeString::UnicodeString() { m_text=0; }
inline UnicodeString::UnicodeString(const wchar_t* s) { ((StringBase<unsigned short>*)this)->StringBase<unsigned short>::StringBase((const unsigned short*)s); }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short>*)this)->releaseBuffer(); }
inline UnicodeString& UnicodeString::operator=(const UnicodeString& s) { ((StringBase<unsigned short>*)this)->set(*(const StringBase<unsigned short>*)&s); return *this; }
class GameTextInterface { public:
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual UnicodeString fetchByValue(AsciiString key,bool* found=0);
};
extern GameTextInterface* TheGameText;
static __declspec(noinline) void appendText005867D0(UnicodeString& out,const AsciiString& key,int count,const UnicodeString& sep) {
 if(count>0) {
  UnicodeString text;
  text.format(TheGameText->fetchByValue(key),count);
  if(out.isEmpty()) ((StringBase<unsigned short>*)&out)->swap(*(StringBase<unsigned short>*)&text);
  else { out+=sep; out+=text; }
 }
}
class Image;
class CommandButton { public: const Image* getButtonImage() const; };
struct Command005868D0 { char at00[0x10]; AsciiString at10; char at14[0x64]; int at78; int at7c; int at80; bool at84; char at85[0x13]; AsciiString at98; int valueAt78() const { return at78; } int valueAt7c() const { return at7c; } int valueAt80() const { return at80; } };
struct Popup005868D0 { char at00[0x10]; int at10; CommandButton* at14; char at18[0x18]; int at30; int at34; char at38[0x10]; int at48; int at4c; };
class BfmeThingBIF { public: void bfmeGoBIF(void*,void*); };
class WindowManager;
// The retail global at 0x012F19E8 (EA's WindowManager*) has one linked
// identity: ?g_rva012F19E8WindowManager@@3PAVWindowManager@@A. Spelling it
// anything else is a second symbol nothing defines, so it can never link.
extern WindowManager* g_rva012F19E8WindowManager;
extern AsciiString key012F4B80,key012F4B84,key012F4B88;
void bfmeGo1074B(int,int,int);
void _bfme_setLivingWorldRegionName(int,const UnicodeString&);
void _bfme_setLivingWorldRegionBonus(int,const UnicodeString&);
void __stdcall updateCountdown005868D0(Popup005868D0* popup) {
 int index=popup->at10;
 if(--popup->at34==0) {
  bfmeGo1074B(index,popup->at48,popup->at4c);
  AsciiString name;
  name.format("Popup%d/ButtonClip/Portrait",index);
  const Image* image=popup->at14->getButtonImage();
  ((BfmeThingBIF*)g_rva012F19E8WindowManager)->bfmeGoBIF(&name,(void*)image);
  _bfme_setLivingWorldRegionName(index,TheGameText->fetchByValue(((Command005868D0*)popup->at14)->at10));
  UnicodeString bonus;
  if(!((Command005868D0*)popup->at14)->at98.isEmpty()) bonus=TheGameText->fetchByValue(((Command005868D0*)popup->at14)->at98);
  if(((Command005868D0*)popup->at14)->at84) { AsciiString last("LW:LastMissionText"); appendText005867D0(bonus,last,1,UnicodeString(L"\n")); }
  else {
   appendText005867D0(bonus,key012F4B80,((Command005868D0*)popup->at14)->valueAt78(),UnicodeString(L"\n"));
   appendText005867D0(bonus,key012F4B84,((Command005868D0*)popup->at14)->valueAt7c(),UnicodeString(L"\n"));
   appendText005867D0(bonus,key012F4B88,((Command005868D0*)popup->at14)->valueAt80(),UnicodeString(L"\n"));
  }
  _bfme_setLivingWorldRegionBonus(index,bonus);
  popup->at30=1;
 }
}

// Retail RVA 0x005880C0, 1167 bytes: per-frame update of the campaign popups,
// slot 5 of the vtable 0x0110BA30 that the constructor 0x00587D40 installs.
// While the campaign screen is up it fills the conquered-region panel once for
// the pending mission, starts a record for every newly active region, drops the
// records whose region is gone, and runs each record through its state handler
// (table 0x0110B9DC; state 0 is updateCountdown005868D0 above) until the state
// settles. It lives in this file because it calls the static text helper.
bool bfmeAskBBC();
void bfmeElseBBC();
// Retail calls both through the incremental-link thunks 0x0002C82C (0x0051A6D0)
// and 0x0000F36C (0x0051AF30).
#pragma comment(linker, "/alternatename:?bfmeAskBBC@@YA_NXZ=?j_0002c82c@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeElseBBC@@YAXXZ=?j_0000f36c@@YAXXZ")
unsigned char Rva0051A6C0GetFlag();
void bfmeGo1067B(int, char);
void _bfme_setLivingWorldRegionConquered(int, const UnicodeString &, const AsciiString &);
void _bfme_setLivingWorldRegionConqueredBonus(int, const UnicodeString &);

// The element type is retail's: the incremental-link thunks 0x0001A1F9 (the
// vector find) and 0x00037DE9 (the map find) both sit where the decorated names
// over LivingWorldRegion pointers hash to. The matched collect() was named
// before that was known and keeps its placeholder item.
class LivingWorldRegion;
struct Rva003C9DD0Item;
class Rva003C9DD0Owner { public: bool collect(_STL::vector<Rva003C9DD0Item *> &out); };
class Rva003C6360 { public: int get(); };
class Rva003C6380 { public: int get(); };
class Rva005855A0Owner { public: void cachedPair(); };
class Gen_00587BB0 { public: void bfmeReset(); };

struct Rva005880C0Logic
{
	unsigned char m_unmodelled00[0x28];
	Rva003C9DD0Owner *m_regions;		// +0x28
	bool m_active;						// +0x2C
	bool m_visible;						// +0x2D
};
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;
#define CAMPAIGN_LOGIC (reinterpret_cast<Rva005880C0Logic *>(TheLivingWorldLogic))

class BfmeHostESM
{
public:
	void *m_vtable;
	int m_state;						// +0x04
};
// Retail 0x012F7048, defined in GameClient/LivingWorld.cpp.
class Rva006092D0State;
extern Rva006092D0State *g_rva012F7048LivingWorld;
#define LIVING_WORLD_STATE (reinterpret_cast<BfmeHostESM *>(g_rva012F7048LivingWorld))

class BfmeCampaignManagerVictorious
{
public:
	unsigned char m_unmodelled00[0x1C];
	bool m_flag1C;
};
class LivingWorldCampaignManager;
extern LivingWorldCampaignManager *TheLivingWorldCampaignManager;
#define CAMPAIGN_MANAGER (reinterpret_cast<BfmeCampaignManagerVictorious *>(TheLivingWorldCampaignManager))

extern int g_bfmeRingReset;

struct Rva005880C0Mission
{
	unsigned char m_unmodelled00[0x0C];
	AsciiString m_region;				// +0x0C
	AsciiString m_title;				// +0x10
	unsigned char m_unmodelled14[0x64];
	int m_value78, m_value7C, m_value80;
	bool m_last;						// +0x84

	int value78() const { return m_value78; }
	int value7C() const { return m_value7C; }
	int value80() const { return m_value80; }
};

struct Rva005880C0Item
{
	Rva005880C0Item(const Rva005880C0Item &other) : m_value(other.m_value) {}
	Rva005880C0Item &operator=(const Rva005880C0Item &other) { m_value = other.m_value; return *this; }
	int m_value;
};

struct Rva005880C0Record
{
	void *m_key;
	float m_position[3];				// +0x04
	_STL::vector<Rva005880C0Item> m_items;	// +0x10
	int m_state;						// +0x1C
	unsigned char m_unmodelled20[0x1C];
};
typedef _STL::map<int, Rva005880C0Record> Rva005880C0Records;
typedef _STL::map<LivingWorldRegion *, int> Rva005880C0Ids;

// Retail keeps the address of the by-value argument in the pass that drops old
// records, which the compiler only does in a function that owns a scoped object.
struct Rva005880C0Scope { ~Rva005880C0Scope() {} };

struct BfmeSplitNode;

class Gen_00587D40;
typedef void (Gen_00587D40::*Rva005880C0Handler)(Rva005880C0Records::iterator);

class Gen_00587D40
{
public:
	void rva005880C0();
	void rva00587E40(LivingWorldRegion *key, int first, int second);
	void rva005878d0(BfmeSplitNode *node);

	__forceinline void dropGoneRecords(_STL::vector<LivingWorldRegion *> &active)
	{
		Rva005880C0Scope scope;
		for (Rva005880C0Ids::iterator id = m_ids.begin(); id != m_ids.end(); )
		{
			Rva005880C0Ids::iterator next = id;
			++next;
			if (_STL::find(active.begin(), active.end(), id->first) == active.end())
				// The matched body names its argument as the bare tree node; a caller
				// passes the one-pointer iterator by value.
				(this->*reinterpret_cast<Rva005880C0Handler>(&Gen_00587D40::rva005878d0))(m_records.find(id->second));
			id = next;
		}
	}
	static void show()
	{
		if (!bfmeAskBBC())
			bfmeElseBBC();
	}

	unsigned char m_unmodelled00[8];
	Rva005880C0Mission *m_mission;		// +0x08
	bool m_shown;						// +0x0C
	int m_cachedFirst;					// +0x10
	int m_cachedSecond;					// +0x14
	Rva005880C0Ids m_ids;				// +0x18
	Rva005880C0Records m_records;		// +0x24
};
// Retail reaches 0x00587E40 through the thunk 0x00002482.
#pragma comment(linker, "/alternatename:?rva00587E40@Gen_00587D40@@QAEXPAVLivingWorldRegion@@HH@Z=?j_00002482@@YAXXZ")

// The record state handlers, retail .rdata 0x0110B9DC: four thunks, reaching
// 0x005868D0 (updateCountdown005868D0 above), 0x00585CF0, 0x00585D60 and
// 0x00585E90. The entries are declared as the thunks they are; the caller reads
// them as member functions.
void j_000162e3();
void j_00032894();
void j_0000514b();
void j_0002a97d();
extern void (*const campaignPopupHandlers[4])();
void (*const campaignPopupHandlers[4])() = { j_000162e3, j_00032894, j_0000514b, j_0002a97d };

static __forceinline void showMission(Gen_00587D40 *self)
{
	if (self->m_mission)
	{
		if (!self->m_shown)
		{
			bool flag = CAMPAIGN_MANAGER && CAMPAIGN_MANAGER->m_flag1C;
			bfmeGo1067B(0, flag);
			_bfme_setLivingWorldRegionConquered(0, TheGameText->fetchByValue(self->m_mission->m_title), self->m_mission->m_region);

			UnicodeString bonus;
			if (self->m_mission->m_last)
			{
				AsciiString last("LW:LastMissionText");
				appendText005867D0(bonus, last, 1, UnicodeString(L"\n"));
			}
			else
			{
				static UnicodeString separator(L" ");
				appendText005867D0(bonus, key012F4B80, self->m_mission->value78(), separator);
				appendText005867D0(bonus, key012F4B84, self->m_mission->value7C(), separator);
				appendText005867D0(bonus, key012F4B88, self->m_mission->value80(), separator);
			}
			_bfme_setLivingWorldRegionConqueredBonus(0, bonus);
			self->m_shown = true;
			self->m_cachedFirst = 0;
			self->m_cachedSecond = 0;
		}
		((Rva005855A0Owner *)self)->cachedPair();
	}
}

void Gen_00587D40::rva005880C0()
{
	if (TheLivingWorldLogic && CAMPAIGN_LOGIC->m_active && CAMPAIGN_LOGIC->m_visible)
	{
		if (!bfmeAskBBC())
			show();
		if (!Rva0051A6C0GetFlag())
			return;

		showMission(this);

		_STL::vector<LivingWorldRegion *> active;
		Rva003C9DD0Owner *regions = CAMPAIGN_LOGIC->m_regions;
		if (regions && LIVING_WORLD_STATE->m_state == 1)
			regions->collect(reinterpret_cast<_STL::vector<Rva003C9DD0Item *> &>(active));
		for (_STL::vector<LivingWorldRegion *>::iterator it = active.begin(); it != active.end(); ++it)
		{
			if (m_ids.find(*it) == m_ids.end())
				rva00587E40(*it, ((Rva003C6360 *)regions)->get(), ((Rva003C6380 *)regions)->get());
		}

		dropGoneRecords(active);
		if (m_records.empty())
			g_bfmeRingReset = 0;

		for (Rva005880C0Records::iterator record = m_records.begin(); record != m_records.end(); )
		{
			Rva005880C0Records::iterator next = record;
			++next;
			int previous;
			do
			{
				previous = record->second.m_state;
				Rva005880C0Handler handler = reinterpret_cast<const Rva005880C0Handler *>(campaignPopupHandlers)[previous];
				(this->*handler)(record);
				if (record->second.m_state == 4)
				{
					m_records.erase(record);
					goto advance;
				}
			} while (record->second.m_state != previous);
			record->second.m_items.clear();
advance:
			record = next;
		}
	}
	else if (bfmeAskBBC())
		((Gen_00587BB0 *)this)->bfmeReset();
}
