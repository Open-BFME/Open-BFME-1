// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Include /Igame/GameEngine/Source /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib

#define _STLP_NO_EXCEPTIONS 1
#include "ascii_string.h"
// stlport
#include <bitset>
#include <vector>

extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)
// Counts one more use of the compared values for the register allocator; emits no code.
#define KEEP_USE(v) { if (v) _WriteBarrier(); else _WriteBarrier(); }

typedef float Real;
typedef int Int;
typedef unsigned int UnsignedInt;
typedef bool Bool;

#include "Lib/Coord3D.h"

#define BFME_HAVE_COORD3D
#define THING_TU_MEMBERS \
	void setPosition(const Coord3D *position);
#include "GameLogic/Object/object.h"
#undef THING_TU_MEMBERS
#undef BFME_HAVE_COORD3D

enum UpdateSleepTime
{
	UPDATE_SLEEP_SPAWN_TOWNSMEN = 30
};

class Team;

// Object-status mask handed to the factory; retail clears its three words inline.
template <int N>
class BitFlags
{
public:
	BitFlags() { memset(this, 0, sizeof(*this)); }

private:
	unsigned long m_bits[3];
};
typedef BitFlags<86> ObjectStatusMaskType;
typedef char ObjectStatusMask0020CE30Size[sizeof(ObjectStatusMaskType) == 12 ? 1 : -1];

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

class ThingFactory
{
public:
	Object *newObject(const ThingTemplate *thing, Team *team,
		const ObjectStatusMaskType &status, UnsignedInt extra);
};

extern ThingFactory *TheThingFactory;

#include "Common/Thing/GameLogicObjectLookup.h"

extern GameLogic *TheGameLogic;

class TerrainLogic
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual Real getGroundHeight(Real x, Real y, Coord3D *normal) const;
};

extern TerrainLogic *TheTerrainLogic;

struct Rva001DB130Node
{
	_STL::vector<void *> m_bfmeValuesAK;	// +0x00
	Int m_0C;
	Rva001DB130Node *m_10;
};

class Rva001DB130
{
public:
	Rva001DB130Node *find(int v);
};

class BfmeListAK
{
public:
	void bfmeAddAK(void *key, void *value);

	void *m_bfmeHeadAK;
	void *m_bfmeRootAK;
};

// Constructs the list above. Retail calls the body at 0x001DB0F0 through ILT
// 0x00048135; that body also serves other two-word types, so its name is
// address-derived.
class Rva001DB0F0List
{
public:
	Rva001DB0F0List();

	void *m_head;
	void *m_root;
};

class SpawnTownsmenBehaviorModuleData
{
public:
	UnsignedInt m_pad[2];
	AsciiString m_townsmanTemplateName;		// +0x08
	Int m_townsmanCount;					// +0x0C
	Real m_offsetX;							// +0x10
	Real m_offsetY;							// +0x14
	UnsignedInt m_updateDelay;				// +0x18
};

class SpawnTownsmenObjectModule
{
public:
	virtual void moduleSlot00();

	const SpawnTownsmenBehaviorModuleData *m_moduleData;	// +0x04
	Object *m_object;										// +0x08
};

class SpawnTownsmenBehaviorInterface
{
public:
	virtual void behaviorSlot00();
};

class UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update() = 0;
};

class SpawnTownsmenBehavior : public SpawnTownsmenObjectModule,
	public SpawnTownsmenBehaviorInterface,
	public UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update();
};

static __forceinline Object *createObject(ThingFactory *factory, const ThingTemplate *thing,
	Team *team, const ObjectStatusMaskType &status, UnsignedInt extra)
{
	return factory->newObject(thing, team, status, extra);
}

// ?townsmenList@@YAAAPAVBfmeListAK@@PAVObject@@@Z absent-from-retail
static inline BfmeListAK *&townsmenList(Object *object)
{
	return *reinterpret_cast<BfmeListAK **>(reinterpret_cast<char *>(object) + 0x364);
}

// ?countLivingTownsmen@@YAXPAVBfmeListAK@@AAH@Z absent-from-retail
static __forceinline void countLivingTownsmen(BfmeListAK *list, Int &living)
{
	Rva001DB130Node *node = reinterpret_cast<Rva001DB130 *>(list)->find(1);
	if (node == 0)
		living = 0;
	else
	{
		_STL::vector<void *>::iterator it = node->m_bfmeValuesAK.begin();
		while (it != node->m_bfmeValuesAK.end())
		{
			Object *townsman = TheGameLogic->findObjectByID((Int)*it);
			if (townsman == 0)
				++it;
			else if (townsman->m_privateStatus & 1)
				it = node->m_bfmeValuesAK.erase(it);
			else
			{
				++it;
				++living;
			}
		}
	}
}

// ?update@SpawnTownsmenBehavior@@UAE?AW4UpdateSleepTime@@XZ
UpdateSleepTime SpawnTownsmenBehavior::update()
{
	Coord3D pos;
	const SpawnTownsmenBehaviorModuleData *data = m_moduleData;
	Object *object = m_object;
	BfmeListAK *list = townsmenList(object);
	Int living = 0;

	if (list == 0)
	{
		// Keep the counter store before the list allocation.
		*reinterpret_cast<volatile Int *>(&living) = 0;
		list = reinterpret_cast<BfmeListAK *>(new Rva001DB0F0List);
		townsmenList(object) = list;
	}
	else
		countLivingTownsmen(list, living);

	if (data->m_townsmanCount - living > 0)
	{
		const ThingTemplate *tmpl = reinterpret_cast<BfmeThingFactory *>(TheThingFactory)->findTemplate(data->m_townsmanTemplateName);
		if (tmpl != 0)
		{
			ObjectStatusMaskType status;
			Object *townsman = createObject(TheThingFactory, tmpl, object->m_team, status, 0);

			Real z = object->m_cachedPos.z + TheTerrainLogic->getGroundHeight(
				object->m_cachedPos.x + data->m_offsetX, data->m_offsetY + object->m_cachedPos.y, 0);
			pos.x = object->m_cachedPos.x + data->m_offsetX;
			pos.y = data->m_offsetY + object->m_cachedPos.y;
			pos.z = z;

			townsman->setPosition(&pos);
			KEEP_USE(townsman != object)
			list->bfmeAddAK((void *)1, (void *)townsman->m_id);
		}
	}

	if (m_moduleData != 0)
		return (UpdateSleepTime)m_moduleData->m_updateDelay;
	return UPDATE_SLEEP_SPAWN_TOWNSMEN;
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:??0Rva001DB0F0List@@QAE@XZ=?j_00048135@@YAXXZ")
