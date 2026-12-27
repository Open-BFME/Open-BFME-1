// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_NO_EXCEPTIONS /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/Common
// stlport
// Retail 0x0058D770, 90 bytes: byte-for-byte the shape of the matched rank
// helper 0x004B24F0 (Rva004B24F0.cpp). It reads an object's experience-level
// node through TheExperienceLevelSystem (ILT 0x0000EDC7) and returns that
// node's rank through ILT 0x000012A8, or 0 when the ILT 0x0000DFC1 gate fails.
// The object arrives in EAX: its only caller, the 0x00594FD0 dump, loads EAX
// and calls directly, so the helper is static and a stub caller makes the
// compiler emit that private convention. Identity stays address-derived.

#include <list>
#include <math.h>
#include "ascii_string.h"
#include "unicode_string.h"
#define BFME_GAMELOGIC_LOOKUP_VISIBLE
#include "Thing/GameLogicObjectLookup.h"
#include "../../Include/Common/NameKeyType.h"

class Overridable
{
public:
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

	void *m_vtbl;
	Overridable *m_nextOverride;		//retail +0x04
};

class ThingTemplateRankView : public Overridable
{
public:
	char m_pad08[0xd0 - 0x08];
	unsigned int m_kindOfD0;			//retail +0xd0
	char m_padD4[0x487 - 0xd4];
	bool m_isTrainable;					//retail +0x487
	char m_pad488[0x4d0 - 0x488];
	int m_order4D0;						//retail +0x4d0
};

template <class T>
class OVERRIDE
{
public:
	operator const T *() const { return operator*(); }
	const T *operator*() const
	{
		if (!m_overridable)
			return 0;
		return (T *)m_overridable->getFinalOverride();
	}

	const T *m_overridable;
};

class Module;

class Object
{
public:
	Module *findModule(NameKeyType key) const;
	const ThingTemplateRankView *getTemplate() const { return m_template; }

	void *m_vtbl;
	OVERRIDE<ThingTemplateRankView> m_template;	//retail +0x04
	char m_pad08[0x74 - 0x08];
	int m_id;							//retail +0x74
	char m_pad78[0x94 - 0x78];
	unsigned int m_status94;			//retail +0x94
	char m_pad98[0x210 - 0x98];
	class Gen_001b2030 *m_210;			//retail +0x210

	class Player *getControllingPlayer() const;
};

struct Iterator004B25D0
{
	void *a;
	void *b;
	Iterator004B25D0() {}
	Iterator004B25D0(const Iterator004B25D0 &other) : a(other.a), b(other.b) {}
};

// The ABI view of the list lookup, whose matched ledger row names this type.
struct Rva0037F190Result;

class ExperienceLevelSystem
{
public:
	void rva0037F190(Rva0037F190Result *, Object *);
	bool at0037E810(Iterator004B25D0);
	int at0037D810(Iterator004B25D0);
	struct Rva0037F220Iterator rva0037F220(struct Rva0037F220Iterator);
};

extern ExperienceLevelSystem *TheExperienceLevelSystem;

struct BfmeFlagHolder;
class BfmeFlagCandidate;
struct BfmeThingEGA;
bool __stdcall bfmeMpSkirmishFlagGate(BfmeFlagHolder *, BfmeFlagCandidate *);
void *__stdcall bfmeGoEGAa(void *, BfmeThingEGA *);

typedef bool (ExperienceLevelSystem::*MpSkirmishFlagGateCall)(Iterator004B25D0);
__forceinline MpSkirmishFlagGateCall Rva0037E810Binding()
{
	union { bool (__stdcall *raw)(BfmeFlagHolder *, BfmeFlagCandidate *); MpSkirmishFlagGateCall member; } fn;
	fn.raw = bfmeMpSkirmishFlagGate;
	return fn.member;
}

typedef int (ExperienceLevelSystem::*GoEGAaCall)(Iterator004B25D0);
__forceinline GoEGAaCall Rva0037D810Binding()
{
	union { void *(__stdcall *raw)(void *, BfmeThingEGA *); GoEGAaCall member; } fn;
	fn.raw = bfmeGoEGAa;
	return fn.member;
}

// ?rank0058D770@@YAHPAVObject@@@Z
static __declspec(noinline) int rank0058D770(Object *object)
{
	Iterator004B25D0 node;
	TheExperienceLevelSystem->rva0037F190((Rva0037F190Result *)&node, object);
	MpSkirmishFlagGateCall check = Rva0037E810Binding();
	if (!(TheExperienceLevelSystem->*check)(node))
		return 0;
	GoEGAaCall rank = Rva0037D810Binding();
	return (TheExperienceLevelSystem->*rank)(node);
}

// Retail 0x0058B610, 415 bytes: a static helper with a private register
// convention (object in ESI, rank out-pointer in EDI, fraction out-pointer in
// EBX), called directly by 0x00593440 below and the 0x00595E60 dump. It stores the
// object's experience rank, then the fraction of the way from this level's
// threshold (ILT 0x0000BC21) to the next level's, clamped to [0,1], or -1
// when there is no reachable next level. Identity stays address-derived.
struct Rva0037F220Iterator
{
	void *m_sentinel;
	void *m_current;
	Rva0037F220Iterator() {}
	Rva0037F220Iterator(const Rva0037F220Iterator &other) : m_sentinel(other.m_sentinel), m_current(other.m_current) {}
};

class Gen_001b2030
{
public:
	bool m(int);

	char m_pad00[0x0c];
	float m_0c;							//retail +0x0c
};

class BfmeSinkBUB
{
public:
	bool bfmeAskBUB(void *);
};

// Retail calls ILT 0x0001E64B, which the ledger defines as ?j_0001e64b@@YAXXZ.
extern "C" void __cdecl __identifier("?bfmeGo934E@BfmeThing934E@@QAEDPAX@Z")() throw(...);
typedef bool (BfmeSinkBUB::*BfmeAskBUBCall)(void *);
template<class T> T iltMemberCall(void (*p)()) { union { void (*plain)(); T member; } call; call.plain = p; return call.member; }

struct BfmeThingEGB;
void *__stdcall bfmeGoEGAb(void *, BfmeThingEGB *);

typedef int (ExperienceLevelSystem::*GoEGAbCall)(Iterator004B25D0);
__forceinline GoEGAbCall Rva0037D840Binding()
{
	union { void *(__stdcall *raw)(void *, BfmeThingEGB *); GoEGAbCall member; } fn;
	fn.raw = bfmeGoEGAb;
	return fn.member;
}


// ?rva0058B610@@YA_NPAVObject@@PAHPAM@Z
static __declspec(noinline) bool rva0058B610(Object *object, int *rank, float *fraction)
{
	Iterator004B25D0 node;
	TheExperienceLevelSystem->rva0037F190((Rva0037F190Result *)&node, object);
	MpSkirmishFlagGateCall check = Rva0037E810Binding();
	if (!(TheExperienceLevelSystem->*check)(node))
		return false;
	GoEGAaCall rankOf = Rva0037D810Binding();
	*rank = (TheExperienceLevelSystem->*rankOf)(node);
	Rva0037F220Iterator nextRaw = TheExperienceLevelSystem->rva0037F220(*(Rva0037F220Iterator *)&node);
	const Iterator004B25D0 &next = *(Iterator004B25D0 *)&nextRaw;
	if ((TheExperienceLevelSystem->*check)(next)
		&& (((BfmeSinkBUB *)TheExperienceLevelSystem)->*iltMemberCall<BfmeAskBUBCall>(__identifier("?bfmeGo934E@BfmeThing934E@@QAEDPAX@Z")))(object))
	{
		int cap;
		if (!object->m_210->m((int)&cap) || *rank < cap)
		{
			float experience = object->m_210->m_0c;
			GoEGAbCall threshold = Rva0037D840Binding();
			float low = (float)(TheExperienceLevelSystem->*threshold)(node);
			float high = (float)(TheExperienceLevelSystem->*threshold)(next);
			if (low < high)
			{
				*fraction = (experience - low) / (high - low);
				if (*fraction < 0.0f)
					*fraction = 0.0f;
				else if (*fraction > 1.0f)
					*fraction = 1.0f;
				goto done;
			}
		}
	}
	*fraction = -1.0f;
done:
	return *rank > 1 || *fraction >= 0.0f;
}

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};

extern NameKeyGenerator *TheNameKeyGenerator;

// Retail 0x001CAF20 through ILT 0x0002BF85: the template an object poses as
// (SpecialDisguiseUpdate), or null.
struct Rva004A5E30OverrideView;
class Rva001CAF20
{
public:
	Rva004A5E30OverrideView *call();
};

// The two timed updates 0x00593440 asks for keep the end frame at +0x20
// (LifetimeUpdate::m_dieFrame) and the frame the countdown runs from at +0x24.
struct Rva00593440UpdateData
{
	char m_pad00[0x10];
	bool m_byte10;						//retail +0x10
};

struct Rva00593440TimedUpdate
{
	void *m_vtbl;
	const Rva00593440UpdateData *m_moduleData;	//retail +0x04
	char m_pad08[0x20 - 0x08];
	unsigned int m_dieFrame;			//retail +0x20
	unsigned int m_frame24;				//retail +0x24
};

struct GameLogicFrameView
{
	char m_pad00[0x3c];
	unsigned int m_frame;				//retail +0x3c
};

extern GameLogic *TheGameLogic;

// The 12-byte record the Palantir reader 0x00594740 shows: 1 is a countdown
// with its remaining fraction, 0 a rank with its progress, 2 neither.
struct Rva00593440Record
{
	int dword_0;
	int dword_4;
	float float_8;
};

// Retail 0x00593440, 482 bytes: the countdown of a summoned or temporarily
// defected object, else its experience rank and progress. It is a real caller
// of 0x0058B610 and makes the compiler emit that helper's private convention.
// Identity stays address-derived.
// ?rva00593440@@YA?AURva00593440Record@@PAVObject@@@Z
Rva00593440Record rva00593440(Object *object)
{
	Rva00593440Record result;
	result.dword_4 = 0;
	result.float_8 = 0;
	result.dword_0 = 0;

	unsigned int startFrame;
	unsigned int endFrame;

	static NameKeyType key_LifetimeUpdate = TheNameKeyGenerator->nameToKey("LifetimeUpdate");
	Rva00593440TimedUpdate *lifetime = (Rva00593440TimedUpdate *)object->findModule(key_LifetimeUpdate);
	if (lifetime)
	{
		const Rva00593440UpdateData *data = lifetime->m_moduleData;
		if (!data->m_byte10)
		{
			result.dword_0 = 1;
			startFrame = lifetime->m_frame24;
			endFrame = lifetime->m_dieFrame;
			goto countdown;
		}
	}

	if (object->m_status94 & 0x20000000)
	{
		static NameKeyType key_TemporarilyDefectUpdate = TheNameKeyGenerator->nameToKey("TemporarilyDefectUpdate");
		Rva00593440TimedUpdate *defect = (Rva00593440TimedUpdate *)object->findModule(key_TemporarilyDefectUpdate);
		if (defect)
		{
			unsigned int dieFrame = defect->m_dieFrame;
			if (dieFrame > 0)
			{
				result.dword_0 = 1;
				startFrame = defect->m_frame24;
				endFrame = dieFrame;
				goto countdown;
			}
		}
	}
	goto rank;

countdown:
	if (endFrame > startFrame)
	{
		result.float_8 = (float)(endFrame - ((GameLogicFrameView *)TheGameLogic)->m_frame) / (float)(endFrame - startFrame);
		if (result.float_8 < 0.0f)
			result.float_8 = 0.0f;
		else if (result.float_8 > 1.0f)
			result.float_8 = 1.0f;
	}
	else
		result.dword_0 = 2;
	goto done;

rank:
	{
		bool disguised = false;
		const ThingTemplateRankView *type = (const ThingTemplateRankView *)((Rva001CAF20 *)object)->call();
		if (type)
			disguised = true;
		else
			type = object->getTemplate();

		if (type->m_isTrainable && rva0058B610(object, &result.dword_4, &result.float_8))
		{
			if (disguised)
				result.dword_4 = 1;
			goto done;
		}
	}
	result.dword_0 = 2;

done:
	return result;
}

// Retail 0x00594FD0, 308 bytes (ret 4 at +0x131, int3 after): the helper's
// only caller. The matched BfmeHostBU::bfmeDieBU (BfmeConv1919.cpp) calls it
// through ILT 0x0003C0AB on TheAptPalantir's BfmeSubBU member. It keeps a
// list of {object id, rank, 0} entries: a qualifying object (template word
// +0xD0 bit 0x2000000 and a selected portrait) not yet listed is inserted in
// template +0x4D0 order, or appended once TheGameLogic +0x3C reaches 6.
struct BfmeRankEntry
{
	int getID() const { return id; }
	int getRank() const { return rank; }
	int id;
	int rank;
	int zero;
};

class BfmeHostBU;

class BfmeSubBU
{
public:
	void bfmeUnlinkBU(BfmeHostBU *host);

	int m_00;
	_STL::list<BfmeRankEntry> m_list;	//retail +0x04
};



class ThingTemplatePortraitShim;
class Image;
const Image * __cdecl _bfme_getSelectedPortraitImage(
	const ThingTemplatePortraitShim *portraitTemplate,
	const ThingTemplatePortraitShim *objectTemplate);

void BfmeSubBU::bfmeUnlinkBU(BfmeHostBU *host)
{
	Object *object = (Object *)host;

	if (!(object->getTemplate()->m_kindOfD0 & 0x2000000))
		return;

	if (!_bfme_getSelectedPortraitImage((const ThingTemplatePortraitShim *)object->getTemplate(), (const ThingTemplatePortraitShim *)object))
		return;

	_STL::list<BfmeRankEntry>::iterator it;
	for (it = m_list.begin(); it != m_list.end(); ++it)
	{
		if ((*it).id == object->m_id)
			return;
	}

	BfmeRankEntry entry;
	entry.id = object->m_id;
	entry.rank = rank0058D770(object);
	entry.zero = 0;

	if (((GameLogicFrameView *)TheGameLogic)->m_frame < 6)
	{
		int order = object->getTemplate()->m_order4D0;
		_STL::list<BfmeRankEntry>::iterator end = m_list.end();
		// The foldable `this &&` term keeps retail's unrotated loop (test at
		// the head, back-edge jmp); a plain condition gets rotated.
		for (it = m_list.begin(); this && it != end; ++it)
		{
			Object *other = TheGameLogic->findObjectByID((*it).id);
			if (other && order < other->getTemplate()->m_order4D0)
				break;
		}
		m_list.insert(it, entry);
	}
	else
		m_list.push_back(entry);
}

inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::UnicodeString(const wchar_t *str)
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase((const unsigned short *)str);
}
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

class Player
{
public:
	bool isLocalPlayer() const;
};

class GameWindow
{
public:
	int winEnable(bool enable);
	int winHide(bool hide);
};

class HotKeyManager;
extern HotKeyManager *TheHotKeyManager;
class Rva005B3270Owner
{
public:
	void remove(GameWindow *window);
};

class WindowManager
{
public:
	void bfme_setAptText(const AsciiString &name, const UnicodeString &text);
	void _bfme_removeNamedAptGadget(const AsciiString &name);
};
extern WindowManager *g_rva012F19E8WindowManager;

class BfmeThingBIF
{
public:
	void bfmeGoBIF(void *name, void *image);
};

class Rva00564010 { public: static void go(); };
void bfmeGoDZEd(int hero);
void bfmeGoDZEc(int hero);
void bfmeGoEAAb(int hero, bool visible);
void bfmeGoEAAc(int hero, bool value);
void bfmeGoEAAd(int hero, bool value);
void bfmeGo1068A(int hero, int percent);
void bfmeGo1068B(int hero, int percent);
void Rva00564E10();

// upstream: GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
__forceinline long fast_float2long_round(float f)
{
	long i;
	__asm {
		fld [f]
		fistp [i]
	}
	return i;
}

class Rva00595E60Body
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02();
	virtual void slot03(); virtual void slot04();
	virtual float slot05();
};

struct Rva00595E60Update
{
	char m_pad000[0x3ac];
	bool m_3ac;
};

class Rva00595E60Object
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02();
	virtual void slot03(); virtual void slot04(); virtual void slot05();
	virtual void slot06(); virtual void slot07(); virtual void slot08();
	virtual void slot09();
	virtual Rva00595E60Update *slot10();

	char m_pad004[0x200 - 4];
	Rva00595E60Body *m_body200;
};

class Rva0058DA50Owner { public: void update(); };

struct Gen_p24pod
{
	_STL::list<BfmeRankEntry>::iterator m_hero;
	const Image *m_image;
	int m_rank;
	int m_experience;
	int m_health;
	bool m_flag14;
	bool m_flag15;
};

class AptPalantirHeroSelector
{
public:
	void rva00595d40();
	void rva0058d930();
	void rva00595e60();

private:
	bool m_active;
	_STL::list<BfmeRankEntry> m_heroes;
	Gen_p24pod m_slots[17];
	bool m_selectAll;
	GameWindow *m_window;
};

// The same lookup as GameLogic::findObjectByID, inlined by the update below.
static inline Object *lookupObject(GameLogic *logic, const ObjectID &id)
{
	if (id == 0)
		return 0;
	ObjectPtrHash &hash = *(ObjectPtrHash *)((char *)logic + 0xb0);
	ObjectPtrHash::iterator it = hash.find(id);
	if (it == hash.end())
		return 0;
	return (*it).second;
}

// Retail 0x00595E60, 1350 bytes: the per-frame update of the hero buttons on
// the palantir. It creates the hidden hot-key window on first use, turns the
// panel on once a listed hero belongs to the local player, then refreshes the
// 17 slots (portrait, rank text, experience and health percent, two flags),
// clears the unused ones, and drops the select-all button when no hero is left.
// It is the real caller that gives 0x0058B610 its private convention.
void AptPalantirHeroSelector::rva00595e60()
{
	if (m_window == 0)
	{
		rva00595d40();
		rva0058d930();
	}

	if (!m_active)
	{
		for (_STL::list<BfmeRankEntry>::iterator it = m_heroes.begin(); it != m_heroes.end(); ++it)
		{
			Object *object = TheGameLogic->findObjectByID((*it).getID());
			if (object && object->getControllingPlayer()->isLocalPlayer())
			{
				Rva00564010::go();
				m_active = true;
				break;
			}
		}
	}

	if (m_active)
	{
		int hero = 0;
		bool shown = false;
		for (_STL::list<BfmeRankEntry>::iterator it = m_heroes.begin(); it != m_heroes.end(); ++it)
		{
			Object *object = lookupObject(TheGameLogic, (*it).getID());
			if (object)
			{
				int rank = 0;
				float experience = 0.0f;
				rva0058B610(object, &rank, &experience);
				bool gained = (*it).getRank() > 0 && rank > (*it).getRank();
				(*it).rank = rank;

				if (object->getControllingPlayer()->isLocalPlayer() && hero < 17)
				{
					Gen_p24pod &slot = m_slots[hero];
					if (it != slot.m_hero)
					{
						bfmeGoDZEd(hero);
						slot.m_hero = it;
					}

					const Image *image = _bfme_getSelectedPortraitImage((const ThingTemplatePortraitShim *)object->getTemplate(), (const ThingTemplatePortraitShim *)object);
					if (image != slot.m_image)
					{
						if (slot.m_image == 0)
							bfmeGoEAAb(hero, true);
						AsciiString name;
						name.format("HeroSelectUI/Hero%d", hero + 1);
						((BfmeThingBIF *)g_rva012F19E8WindowManager)->bfmeGoBIF(&name, (void *)image);
						slot.m_image = image;
					}

					if (rank != slot.m_rank)
					{
						AsciiString name;
						name.format("APT:PalantirHero%dRank", hero + 1);
						UnicodeString text;
						text.format(L"%d", rank);
						g_rva012F19E8WindowManager->bfme_setAptText(name, text);
						slot.m_rank = rank;
					}

					int percent;
					if (experience >= 0.0f)
						percent = fast_float2long_round(floor(experience * 100.0f + 0.5f));
					else
						percent = 0;
					if (percent != slot.m_experience)
					{
						bfmeGo1068B(hero, percent);
						slot.m_experience = percent;
					}

					int health;
					Rva00595E60Body *body = ((Rva00595E60Object *)object)->m_body200;
					if (body)
					{
						int value = (int)(body->slot05() * 100.0f + 0.5f);
						if (value > 100)
							value = 100;
						else if (value < 0)
							value = 0;
						health = value;
					}
					else
						health = 100;
					if (health != slot.m_health)
					{
						bfmeGo1068A(hero, health);
						slot.m_health = health;
					}

					Rva00595E60Update *update = ((Rva00595E60Object *)object)->slot10();
					bool flag14 = update && update->m_3ac;
					if (flag14 != slot.m_flag14)
					{
						bfmeGoEAAc(hero, flag14);
						slot.m_flag14 = flag14;
					}

					bool flag15 = (*it).zero > 0;
					if (flag15 != slot.m_flag15)
					{
						bfmeGoEAAd(hero, flag15);
						slot.m_flag15 = flag15;
					}

					if (gained)
						bfmeGoDZEc(hero);
					shown = true;
					++hero;
				}
				if ((*it).zero > 0)
					--(*it).zero;
			}
		}

		for (; hero < 17; ++hero)
		{
			Gen_p24pod &slot = m_slots[hero];
			if (slot.m_hero != m_heroes.end())
			{
				bfmeGoDZEd(hero);
				slot.m_hero = m_heroes.end();
			}
			if (slot.m_image != 0)
			{
				bfmeGoEAAb(hero, false);
				AsciiString name;
				name.format("HeroSelectUI/Hero%d", hero + 1);
				g_rva012F19E8WindowManager->_bfme_removeNamedAptGadget(name);
				slot.m_image = 0;
			}
			slot.m_rank = -1;
			slot.m_experience = -1;
			slot.m_health = -1;
			slot.m_flag14 = false;
			if (slot.m_flag15)
			{
				bfmeGoEAAd(hero, false);
				slot.m_flag15 = false;
			}
		}

		if (shown)
			((Rva0058DA50Owner *)this)->update();
		else if (m_selectAll)
		{
			if (m_window)
			{
				if (TheHotKeyManager)
					((Rva005B3270Owner *)TheHotKeyManager)->remove(m_window);
				m_window->winEnable(false);
				m_window->winHide(true);
			}
			Rva00564E10();
			m_selectAll = false;
		}
	}
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?call@Rva001CAF20@@QAEPAURva004A5E30OverrideView@@XZ=?bfmeGoERH@BfmeHostERH@@QAEHXZ")
#pragma comment(linker, "/alternatename:?_bfme_removeNamedAptGadget@WindowManager@@QAEXABVAsciiString@@@Z=?invoke@Rva0046B2A0@@QAEXXZ")
