// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Include
// stlport
// ?rva0038F7B0@GameLogic@@QAEXPAUObjectMapVector@@PBW4KindOfType@@1_N@Z  (EA: GameLogic::loadAllObjects)
// Retail 0x0038F7B0..0x003900CF (2335 bytes, ret 0x10). Sole caller GameLogic::startNewGame.
// ?createBridgeObjectsRva003916F0@GameLogic@@QAEX_N@Z
// Retail 0x003916F0..0x00391944 (596 bytes, ret 4): the bridge-object phase of
// GameLogic::startNewGame (ILT 0x0002835D), which passes its vector to 0x0038F7B0.
#include <math.h>
#include <string.h>
#define __PLACEMENT_VEC_NEW_INLINE  // always.h defines array placement-new itself
#include "matrix3d.h"
#include <set>
#include <vector>
#include "ascii_string.h"
#include "Lib/Coord3D.h"

typedef bool Bool;
#define TRUE true
#define FALSE false
typedef int Int;
typedef float Real;
typedef unsigned int UnsignedInt;

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

enum NameKeyType { NAMEKEY_INVALID = 0 };
enum KindOfType { KINDOF_INVALID = -1 };
enum PathfindLayerEnum { LAYER_INVALID = 0 };

// Incremental-link thunks whose target rows carry a different ABI than this
// caller witnesses: ILT 0x000050C9 -> 0x001A7A90 and ILT 0x00037F83 -> 0x001A34C0
// are ledgered as free __stdcall functions, but both calls here load
// ECX = TheTerrainLogic and push (template, &pos, &mtx, scale); ILT 0x0001BE82 ->
// 0x000E0640 is ledgered as SidesList::addSide(const Dict *) but receives
// ECX = ThePlayerList, a by-value AsciiString and the MapObject, and returns the
// Team. Until those rows are re-identified the calls are bound by ILT name.
void j_000050c9();
void j_00037f83();
void j_0001be82();

class StaticNameKey { public: NameKeyType key() const; };
extern const StaticNameKey TheKey_originalOwner;         // 0x012A7778 "originalOwner"
extern const StaticNameKey TheKey_alignToTerrain;        // 0x012A7910 "alignToTerrain"
extern const StaticNameKey TheKey_objectPrototypeScale;  // 0x012A7800 "objectPrototypeScale"

class Dict
{
public:
	AsciiString getAsciiString(NameKeyType key, Bool *exists = 0) const;
	Real getReal(NameKeyType key, Bool *exists = 0) const;
	Bool getBool(NameKeyType key, Bool *exists = 0) const;
};

class ThingTemplate;
class Object;
class Team;

// Retail MapObject::getThingTemplate 0x00087E80 and getLocation 0x00087CC0
// (opaque ledger names).
struct BfmeSlotJA;
class BfmeThing932A { public: BfmeSlotJA *bfmeGo932A(); };
class BfmeRetBWF;
class BfmeThingBWF { public: BfmeRetBWF *bfmeGoBWF(); };

class MapObject
{
public:
	const ThingTemplate *getThingTemplate()
	{
		return reinterpret_cast<const ThingTemplate *>(reinterpret_cast<BfmeThing932A *>(this)->bfmeGo932A());
	}
	const Coord3D *getLocation()
	{
		return reinterpret_cast<const Coord3D *>(reinterpret_cast<BfmeThingBWF *>(this)->bfmeGoBWF());
	}
	__forceinline Real getAngle() const { return m_angle; }
	char m_pad00[4];
	MapObject *m_next;
	char m_pad08[0x14];
	Real m_angle;
	UnsignedInt m_flags;
	Dict m_properties;
};
class BfmeMapObjectListHolder { public: MapObject *m_head; };
extern BfmeMapObjectListHolder *BfmeTheMapObjectListHolder;
void handleNameChange(MapObject *mapObj);

class AssetList;

class Overridable { public: void *m_vtbl; Overridable *m_nextOverride; };
class Rva0013CF30Owner : public Overridable { public: Overridable *resolveFinalOverride(); };

class ThingTemplate
{
public:
	Bool isKindOf(KindOfType kind) const;
	void rva00144DC0(AssetList &assets, void *mode);
	__forceinline UnsignedInt getWord(UnsignedInt pos) const { return m_kindOf[pos >> 5]; }
	static __forceinline UnsignedInt maskBit(UnsignedInt pos) { return (UnsignedInt)1 << (pos & 31); }
	__forceinline Bool testKind(UnsignedInt kind) const
	{
		return (getWord(kind) & maskBit(kind)) != 0;
	}
	char m_pad000[0xc8];
	UnsignedInt m_kindOf[4];
	char m_pad0d8[0x398 - 0xd8];
	Real m_f398;
	char m_pad39c[0x3c0 - 0x39c];
	Real m_assetScale;
	char m_pad3c4[0x485 - 0x3c4];
	Bool m_b485;
	char m_pad486[0x48b - 0x486];
	Bool m_b48b;
	Bool m_b48c;
};

static __forceinline const ThingTemplate *resolveFinalOverride(const ThingTemplate *tt)
{
	return (const ThingTemplate *)((Rva0013CF30Owner *)tt)->resolveFinalOverride();
}

template <int NUMBITS> class BitFlags
{
public:
	__forceinline BitFlags() { memset(m_bits, 0, sizeof(m_bits)); }
	UnsignedInt m_bits[(NUMBITS + 31) / 32];
};
typedef BitFlags<86> ObjectStatusBits;
struct AssetLoadMode { __forceinline AssetLoadMode() : m_mode(0) {} unsigned char m_mode; };

class ThingFactory
{
public:
	Object *newObject(const ThingTemplate *tmplate, Team *team, const ObjectStatusBits &status, UnsignedInt flags);
};
extern ThingFactory *TheThingFactory;
// Retail defines the lookup as BfmeThingFactory::findTemplate (0x00137E80).
class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

class Drawable { public: char m_pad[0x110]; UnsignedInt m_status; };

class CreateModuleInterface { public: virtual void slot0(); virtual void onBuildComplete(); };
class BehaviorModuleInterface { public: virtual void s0(); virtual void s1(); virtual void s2(); virtual CreateModuleInterface *getCreate(); };
class BehaviorModule { public: char m_pad[0xc]; BehaviorModuleInterface m_iface; };

class Thing
{
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
	virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
	virtual Drawable *getDrawable();
	Bool isKindOf(KindOfType kind) const;
	void setOrientation(Real angle);
	void setPosition(const Coord3D *pos);
	void rva00132200(const Matrix3D *mtx);
};

class Object : public Thing
{
public:
	void updateObjValuesFromMapProperties(Dict *props);
	void setLayer(PathfindLayerEnum layer);
	void onLevelStart(Dict *props);
	char m_pad004[0x1f0 - 4];
	BehaviorModule **m_behaviors;
};

class Team { public: __forceinline void setActive() { if (!m_active) { m_wasActive = TRUE; m_active = TRUE; } } char m_pad[0x31]; Bool m_active; Bool m_wasActive; };
class Player { public: __forceinline Team *getDefaultTeam() { return m_neutral; } char m_pad[0x230]; Team *m_neutral; };
class PlayerList
{
public:
	char m_pad[0x14];
	__forceinline Player *getNeutralPlayer() { return m_players[0]; }
	Player *m_players[1];
};
extern PlayerList *ThePlayerList;

class Rva001AD080TerrainLogic
{
public:
	void placeAt001AD080(const ThingTemplate *t, const Coord3D *pos, const Matrix3D *mtx, Real scale);
};

class TerrainLogic
{
public:
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
	virtual Real getGroundHeight(Real x, Real y, Coord3D *normal = 0);
	virtual Real getHeightAndNormal(Real x, Real y, Bool a, Coord3D *normal, Bool b);
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
	virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
	virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
	virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
	virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
	virtual void v43(); // addBridgeToLogic (symbols.csv: Snapshot-vtable slot 43)
	virtual void addLandmarkBridgeToLogic(Object *bridgeObj);
	PathfindLayerEnum getLayerForDestination(Object *obj, const Coord3D *pos);
	__forceinline void placeTree(const ThingTemplate *t, const Coord3D *pos, const Matrix3D *mtx, Real scale)
	{
		((Rva001AD080TerrainLogic *)this)->placeAt001AD080(t, pos, mtx, scale);
	}
	__forceinline void addShrub(const ThingTemplate *t, const Coord3D *pos, const Matrix3D *mtx, Real scale)
	{
		union { void (*entry)(); void (TerrainLogic::*member)(const ThingTemplate *, const Coord3D *, const Matrix3D *, Real); } call;
		call.entry = j_000050c9;
		(this->*call.member)(t, pos, mtx, scale);
	}
	__forceinline void addProp(const ThingTemplate *t, const Coord3D *pos, const Matrix3D *mtx, Real scale)
	{
		union { void (*entry)(); void (TerrainLogic::*member)(const ThingTemplate *, const Coord3D *, const Matrix3D *, Real); } call;
		call.entry = j_00037f83;
		(this->*call.member)(t, pos, mtx, scale);
	}
};
extern TerrainLogic *TheTerrainLogic;

class Pathfinder { public: void addObjectToPathfindMap(Object *obj); };
struct AIData
{
	char m_pad[0xd4];
	Bool m_useTrees;
	char m_pad2[3];
	AsciiString m_treeName[3];
	Real m_treeScale;
	Bool m_noShrubs;
};
class AI { public: __forceinline const AIData *getAiData() const { return m_data; } char m_pad[0xc]; Pathfinder *m_pathfinder; char m_pad2[4]; AIData *m_data; };
extern AI *TheAI;

class RecorderClass { public: Bool isMultiplayer(); };
extern RecorderClass *TheRecorder;
class GameLODManager { public: char m_pad[0x16c4]; Int m_level; };
extern GameLODManager *TheGameLODManager;
class Rva009EB960 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void update(); };
extern Rva009EB960 *Rva0134FAA0;
class GameEngine { public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void serviceWindowsOS(); };
extern GameEngine *TheGameEngine;
void Rva0090F050();
void Rva009EBAC0(Int assets);
Real normalizeAngle(Real angle);
void makeAlignToNormalMatrix(Real angle, const Coord3D &pos, const Coord3D &normal, Matrix3D &mtx);

struct Rva001408C0Target;
typedef _STL::_Rb_tree<Rva001408C0Target *, Rva001408C0Target *, _STL::_Identity<Rva001408C0Target *>,
	_STL::less<Rva001408C0Target *>, _STL::allocator<Rva001408C0Target *> > AssetTree;
template <> AssetTree::~_Rb_tree();

struct AssetTreeHeader { unsigned char m_color; void *m_parent; void *m_left; void *m_right; };
class BfmeThingAUC { public: void bfmeGoAUC(); };

class AssetList
{
public:
	__forceinline AssetList()
	{
		m_header = 0;
		m_header = (AssetTreeHeader *)_STL::__node_alloc<true, 0>::allocate(0x14);
		m_count = 0;
		m_header->m_color = 0;
		m_header->m_parent = 0;
		m_header->m_left = m_header;
		m_header->m_right = m_header;
		m_pad = 0;
		m_changed = true;
	}
	__forceinline ~AssetList() { ((AssetTree *)this)->~AssetTree(); }
	__forceinline void clear() { ((BfmeThingAUC *)this)->bfmeGoAUC(); }
	AssetTreeHeader *m_header;
	UnsignedInt m_count;
	UnsignedInt m_compare;
	UnsignedInt m_pad;
	Bool m_changed;
};

// Created-object records: object pointer then map-object pointer (0x0038EB40 copies both).
struct Gen_t_0038eb40_p8cd { Object *first; MapObject *second; };
typedef Gen_t_0038eb40_p8cd ObjectMapPair;
// Retail's push_back (0x0038EB40) and reallocating insert (0x0038BAD0) are the
// STLport members of this vector and stay visible here: VC7.1 then proves that
// neither 0x0038F7B0 nor push_back retains the caller's vector, which keeps its
// begin pointer in EBP across 0x003916F0's level-start loop. Only the element
// construct stays out of line (0x00385CC0 through ILT 0x0002A56D).
namespace _STL {
template <> void _Construct<Gen_t_0038eb40_p8cd, Gen_t_0038eb40_p8cd>(Gen_t_0038eb40_p8cd *__p, const Gen_t_0038eb40_p8cd &__val);
}
struct ObjectMapVector : public _STL::vector<ObjectMapPair>
{
};
typedef ObjectMapVector BridgeVector003916F0;
typedef ObjectMapPair BridgePair003916F0;

static __forceinline void serviceOS()
{
	Sleep(0);
	if (TheGameEngine)
		TheGameEngine->serviceWindowsOS();
}

class GameLogic
{
public:
	void rva0038F7B0(ObjectMapVector *created, const KindOfType *skipKind, const KindOfType *requireKind, Bool loadingSaveGame);
	void createBridgeObjectsRva003916F0(Bool loadingSaveGame);
	__forceinline Int getGameMode() const { return m_gameMode; }
	char m_pad[0x10c];
	Int m_gameMode;
};
extern GameLogic *TheGameLogic;

void GameLogic::rva0038F7B0(ObjectMapVector *created, const KindOfType *skipKind, const KindOfType *requireKind, Bool loadingSaveGame)
{
	Bool useTrees = TRUE;
	const ThingTemplate *treeA = ((BfmeThingFactory *)TheThingFactory)->findTemplate(TheAI->getAiData()->m_treeName[0]);
	const ThingTemplate *treeB = ((BfmeThingFactory *)TheThingFactory)->findTemplate(TheAI->getAiData()->m_treeName[1]);
	if (treeB == 0)
		treeA = 0;
	const ThingTemplate *treeC = ((BfmeThingFactory *)TheThingFactory)->findTemplate(TheAI->getAiData()->m_treeName[2]);
	if (treeC == 0)
		treeA = 0;
	Bool useOverrides = FALSE;
	Bool multiplayer = TheRecorder->isMultiplayer();
	if (TheGameLogic->getGameMode() == 6)
		multiplayer = FALSE;
	if (TheGameLogic->getGameMode() == 2)
		multiplayer = FALSE;
	if (!multiplayer)
	{
		if (TheAI->getAiData()->m_useTrees && TheGameLODManager->m_level <= 1 && treeA)
		{
			useOverrides = TRUE;
			treeA = resolveFinalOverride(treeA);
			treeB = resolveFinalOverride(treeB);
			treeC = resolveFinalOverride(treeC);
		}
		useTrees = !TheAI->getAiData()->m_noShrubs;
	}

	AssetList assets;
	Int count = 0;
	for (MapObject *mapObj = BfmeTheMapObjectListHolder->m_head; mapObj; mapObj = mapObj->m_next)
	{
		Rva0134FAA0->update();
		Rva0090F050();
		serviceOS();
		if (mapObj->m_flags & 0x36)
			continue;
		serviceOS();
		handleNameChange(mapObj);
		const ThingTemplate *thingTemplate = mapObj->getThingTemplate();
		if (thingTemplate == 0)
			continue;
		if (thingTemplate->m_b485)
			continue;
		if (skipKind && thingTemplate->testKind(*skipKind))
			continue;
		if (requireKind && !thingTemplate->testKind(*requireKind))
			continue;
		if ((thingTemplate->m_kindOf[0] & 0x40) && !useTrees)
			continue;

		const Coord3D *loc = mapObj->getLocation();
		Coord3D pos;
		pos.x = loc->x;
		pos.y = loc->y;
		pos.z = loc->z;
		pos.z += TheTerrainLogic->getGroundHeight(pos.x, pos.y);
		Real angle = normalizeAngle(mapObj->getAngle());
		Bool isProp = (thingTemplate->m_kindOf[3] >> 3) & 1;
		if ((thingTemplate->m_kindOf[1] & 0x40000) && thingTemplate->m_f398 == 0.0f)
			isProp = TRUE;
		if (isProp || (thingTemplate->m_kindOf[2] & 0x20000000) || thingTemplate->isKindOf((KindOfType)0x5e))
		{
			Dict *props = &mapObj->m_properties;
			Bool hasScale;
			Real scaleFactor = props->getReal(TheKey_objectPrototypeScale.key(), &hasScale);
			Matrix3D mtx(true);
			Bool align;
			if (props->getBool(TheKey_alignToTerrain.key(), &align) && align)
			{
				Coord3D normal;
				TheTerrainLogic->getHeightAndNormal(pos.x, pos.y, TRUE, &normal, TRUE);
				Coord3D zero;
				zero.x = 0.0f;
				zero.y = 0.0f;
				zero.z = 0.0f;
				makeAlignToNormalMatrix(angle, zero, normal, mtx);
			}
			else
			{
				mtx.Rotate_Z(mapObj->m_angle);
			}
			Real scale = thingTemplate->m_assetScale;
			if (hasScale)
				scale *= scaleFactor;
			AssetLoadMode mode;
			((ThingTemplate *)thingTemplate)->rva00144DC0(assets, &mode);
			if (++count == 20)
			{
				count = 0;
				Rva009EBAC0((Int)&assets);
				assets.clear();
			}
			if (loadingSaveGame)
				continue;
			if (thingTemplate->isKindOf((KindOfType)0x5d))
			{
				if (treeA && useOverrides)
				{
					if (thingTemplate->m_b48b && thingTemplate->m_b48c)
						thingTemplate = treeA;
					else if (!thingTemplate->m_b48b && thingTemplate->m_b48c)
						thingTemplate = treeB;
					else
						thingTemplate = treeC;
					scale = TheAI->getAiData()->m_treeScale;
				}
				if (useTrees)
					TheTerrainLogic->placeTree(thingTemplate, &pos, &mtx, scale);
			}
			else if (thingTemplate->isKindOf((KindOfType)0x5e))
				TheTerrainLogic->addShrub(thingTemplate, &pos, &mtx, scale);
			else
				TheTerrainLogic->addProp(thingTemplate, &pos, &mtx, scale);
		}
		else
		{
			Dict *props = &mapObj->m_properties;
			AsciiString originalOwner = props->getAsciiString(TheKey_originalOwner.key());
			union { void (*entry)(); Team *(PlayerList::*member)(AsciiString, MapObject *); } validateTeam;
			validateTeam.entry = j_0001be82;
			Team *team = (ThePlayerList->*validateTeam.member)(originalOwner, mapObj);
			if (ThePlayerList->getNeutralPlayer()->getDefaultTeam() == team && strncmp("Player_", originalOwner.str(), 7) == 0)
				continue;
			AssetLoadMode mode;
			((ThingTemplate *)thingTemplate)->rva00144DC0(assets, &mode);
			if (++count == 20)
			{
				count = 0;
				Rva009EBAC0((Int)&assets);
				assets.clear();
			}
			if (loadingSaveGame)
				continue;
			ObjectStatusBits status;
			Object *obj = TheThingFactory->newObject(thingTemplate, team, status, 0);
			if (obj)
			{
				if ((mapObj->m_flags & 1) || obj->isKindOf((KindOfType)5))
				{
					Drawable *draw = obj->getDrawable();
					if (draw)
						draw->m_status |= 1;
				}
				Bool align;
				if (props->getBool(TheKey_alignToTerrain.key(), &align) && align)
				{
					Coord3D zero;
					zero.x = 0.0f;
					zero.y = 0.0f;
					zero.z = 0.0f;
					Coord3D normal;
					TheTerrainLogic->getHeightAndNormal(pos.x, pos.y, TRUE, &normal, TRUE);
					Matrix3D mtx;
					makeAlignToNormalMatrix(angle, zero, normal, mtx);
					obj->rva00132200(&mtx);
				}
				else
				{
					obj->setOrientation(angle);
				}
				obj->setPosition(&pos);
				obj->updateObjValuesFromMapProperties(props);
				obj->setLayer(TheTerrainLogic->getLayerForDestination(obj, &pos));
				serviceOS();
				Rva0134FAA0->update();
				Rva0090F050();
				for (BehaviorModule **m = obj->m_behaviors; *m; ++m)
				{
					serviceOS();
					CreateModuleInterface *create = (*m)->m_iface.getCreate();
					if (create)
						create->onBuildComplete();
				}
				team->setActive();
				TheAI->m_pathfinder->addObjectToPathfindMap(obj);
				serviceOS();
				ObjectMapPair entry;
				entry.first = obj;
				entry.second = mapObj;
				created->push_back(entry);
				serviceOS();
			}
		}
	}
	Rva009EBAC0((Int)&assets);
}

// The 0x14-byte asset group: its constructor is retail 0x00143B20 (ILT
// 0x0002FB80) and its cleanup is the pointer-set tree destructor, as the
// AssetCatalog.cpp and ImageLoad.cpp views spell it.
class BfmeList950B
{
public:
	BfmeList950B();
	~BfmeList950B() { ((AssetTree *)this)->~AssetTree(); }
	AssetTreeHeader *m_header;
	UnsignedInt m_count;
	UnsignedInt m_compare;
	UnsignedInt m_pad;
	Bool m_changed;
};

// RVA003916F0: create the bridge map objects first (Zero Hour startNewGame's
// "Special case, load any bridge map objects" loop), then the
// WALK_ON_TOP_OF_WALL objects through 0x0038F7B0, then start every created
// object's level. The exact method name is not established.
void GameLogic::createBridgeObjectsRva003916F0(Bool loadingSaveGame)
{
	BridgeVector003916F0 created;
	for (MapObject *map = BfmeTheMapObjectListHolder->m_head; map; map = map->m_next)
	{
		Rva0134FAA0->update();
		Rva0090F050();
		if (map->m_flags & 0x36)
			continue;
		const ThingTemplate *thing = map->getThingTemplate();
		if (!thing || !thing->m_b485)
			continue;
		AssetLoadMode flag;
		BfmeList950B extra;
		((ThingTemplate *)thing)->rva00144DC0(reinterpret_cast<AssetList &>(extra), &flag);
		Rva009EBAC0((Int)&extra);
		if (!loadingSaveGame)
		{
			Team *team = ThePlayerList->getNeutralPlayer()->getDefaultTeam();
			Object *obj = TheThingFactory->newObject(thing, team, ObjectStatusBits(), 0);
			if (obj)
			{
				const Coord3D *loc = map->getLocation();
				Coord3D pos;
				pos.x = loc->x;
				pos.y = loc->y;
				pos.z = loc->z;
				pos.z += TheTerrainLogic->getGroundHeight(pos.x, pos.y);
				Real angle = map->getAngle();
				Real normalized = normalizeAngle(angle);
				obj->setOrientation(normalized);
				obj->setPosition(&pos);
				if (thing->m_b485)
					TheTerrainLogic->addLandmarkBridgeToLogic(obj);
				BridgePair003916F0 pair;
				pair.first = obj;
				pair.second = map;
				created.push_back(pair);
				obj->updateObjValuesFromMapProperties(&map->m_properties);
			}
		}
	}
	{
		// KINDOF 59 (WALK_ON_TOP_OF_WALL, retail kind-name table 0x00EAA068)
		// as 0x0038F7B0's required-kind filter.
		KindOfType progress = (KindOfType)59;
		rva0038F7B0(&created, 0, &progress, loadingSaveGame);
	}
	BridgeVector003916F0::iterator last = created.end();
	for (BridgeVector003916F0::iterator it = created.begin(); it != last; ++it)
	{
		Rva0134FAA0->update();
		Rva0090F050();
		it->first->onLevelStart(&it->second->m_properties);
	}
}
