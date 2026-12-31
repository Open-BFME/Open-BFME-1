// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Include /Iinputs/reference/shims/buddythread /Iinputs/reference/shims/sweep
// stlport
// ?rva0038F7B0@GameLogic@@QAEXPAUObjectMapVector@@PBW4KindOfType@@1_N@Z  (EA: GameLogic::loadAllObjects)
// Retail 0x0038F7B0..0x003900CF (2335 bytes, ret 0x10). Sole caller GameLogic::startNewGame.
// ?createBridgeObjectsRva003916F0@GameLogic@@QAEX_N@Z
// Retail 0x003916F0..0x00391944 (596 bytes, ret 4): the bridge-object phase of
// GameLogic::startNewGame (ILT 0x0002835D), which passes its vector to 0x0038F7B0.
// Load-bearing: VC7.1 orders two stack reloads in startNewGame (+0x131b, edi/ebx) by
// the number of front-end symbols ahead of it. The compare() of d47d2ffd34 in
// ascii_string.h flipped them; this declaration restores retail's order.
class LivingWorldRegion;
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
extern "C" void __identifier("?Rva001A7A90AddShrub@@YGXPBVThingTemplate@@PBUCoord3D@@MM@Z")() throw(...);
extern "C" void __identifier("?rva001A34C0@@YGXHHPAVMatrix3D@@H@Z")() throw(...);
extern "C" void __identifier("?Rva000E0640@PlayerList@@QAEPAVTeam@@VAsciiString@@PAVMapObject@@@Z")() throw(...);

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
		call.entry = __identifier("?Rva001A7A90AddShrub@@YGXPBVThingTemplate@@PBUCoord3D@@MM@Z");
		(this->*call.member)(t, pos, mtx, scale);
	}
	__forceinline void addProp(const ThingTemplate *t, const Coord3D *pos, const Matrix3D *mtx, Real scale)
	{
		union { void (*entry)(); void (TerrainLogic::*member)(const ThingTemplate *, const Coord3D *, const Matrix3D *, Real); } call;
		call.entry = __identifier("?rva001A34C0@@YGXHHPAVMatrix3D@@H@Z");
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
	// Inlined copy of the constructor; the tag keeps the retail name for 0x00143B20.
	// ??0AssetList@@QAE@H@Z absent-from-retail
	__forceinline explicit AssetList(int)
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
	void startNewGame(Bool loadingSaveGame);
	void bfmePopulateGameReport(class GameInfo *game, Int *localSlot);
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

	AssetList assets(0);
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
			validateTeam.entry = __identifier("?Rva000E0640@PlayerList@@QAEPAVTeam@@VAsciiString@@PAVMapObject@@@Z");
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

// ===== startNewGame port (sandbox) =====
#include <windows.h>
#include <stdio.h>
extern "C" __declspec(dllimport) void* __stdcall GetSystemMenu(void*,int);
extern "C" __declspec(dllimport) int __stdcall EnableMenuItem(void*,unsigned,unsigned);
#define SC_CLOSE 0xf060
#define MF_GRAYED 1
#define MF_ENABLED 0
#include <set>
#include <hash_map>
#include <vector>
#include <string>
#include "ascii_string.h"
template<class T,int N> inline T &F(void *p) { return *(T*)((char*)p+N); }
class GameInfo;
typedef ObjectMapPair ObjectMap00394260;
typedef ObjectMapVector ObjectMapVector00394260;
struct Coord00394260 { float x,y,z; };
struct Region00394260 { Coord00394260 lo,hi; };
struct Matrix00394260 {
 float m[3][4];
 Matrix00394260() {
  m[0][0]=1; m[0][1]=0; m[0][2]=0; m[0][3]=0;
  m[1][0]=0; m[1][1]=1; m[1][2]=0; m[1][3]=0;
  m[2][0]=0; m[2][1]=0; m[2][2]=1; m[2][3]=0;
 }
};
struct Encoded00394260 { unsigned uninitialised,value; Encoded00394260(bool b):value(b?0x637ab774:0x412a3267) {} Encoded00394260(const Encoded00394260 &b):value(b.value) {} ~Encoded00394260() {} };
struct Rva001408C0Target;
struct AssetList00394260 {
 _STL::set<Rva001408C0Target*> prototypes;
 unsigned field_c; bool changed;
 AssetList00394260():field_c(0),changed(true) {}
};
#include <bitset>
struct Flags00394260 { _STL::bitset<86> bits; };
typedef unsigned short WideChar; typedef bool Bool; typedef unsigned UnsignedInt;
#include "GameNetwork/GameSpy/BuddyThread.h"
typedef BuddyRequest Message00394260;
inline const char *str00394260(const AsciiString &s) { void *p=*(void* const*)&s; return p?(const char*)p+8:""; }
class Receiver00394260 {};
extern char *CommandsAt012ED5F4;
extern float g_Va012F089C;
extern void *g_Va012F7090;
class StaticNameKey; extern const StaticNameKey TheKey_InitialCameraPosition;
extern void *ApplicationHWnd;
extern bool g_deepCRC;
extern bool g_liteCRC;
extern int BfmeSavedClientFrame;
class GameEngine; extern GameEngine *TheGameEngine;
extern unsigned int fadeQueueKey;
class PartitionManager; extern PartitionManager *ThePartitionManager;
class ShroudManager; extern ShroudManager *TheShroudManager;
class TaintManager; extern TaintManager *TheTaintManager;
class GlobalData; extern GlobalData *TheWritableGlobalData;
class BfmeMapObjectListHolder; extern BfmeMapObjectListHolder *BfmeTheMapObjectListHolder;
class MultiplayerSettings; extern MultiplayerSettings *TheMultiplayerSettings;
class BfmeGenAE; extern "C" BfmeGenAE *__identifier("?TheNameKeyGenerator@@3PAVNameKeyGenerator@@A");
#define TheBfmeGenAE __identifier("?TheNameKeyGenerator@@3PAVNameKeyGenerator@@A")
class RecorderClass; extern RecorderClass *TheRecorder;
class StatsCollector; extern StatsCollector *TheStatsCollector;
class AudioManager; extern AudioManager *TheAudio;
class PlayerList; extern PlayerList *ThePlayerList;
class PlayerTemplateStore; extern PlayerTemplateStore *ThePlayerTemplateStore;
class TeamFactory; extern TeamFactory *TheTeamFactory;
class Radar; extern Radar *TheRadar;
class Watchdog; extern Watchdog *Watchdog0040F780;
class GameState; extern GameState *TheGameState;
class ThingFactory; extern ThingFactory *TheThingFactory;
extern unsigned char g_Va012EF1DC;
class AI; extern AI *TheAI;
class SidesList; extern SidesList *TheSidesList;
class TerrainLogic; extern TerrainLogic *TheTerrainLogic;
class GhostObjectManager; extern GhostObjectManager *TheGhostObjectManager;
class VictorySystem; extern VictorySystem *TheVictorySystem;
class LuaScriptEngine; extern LuaScriptEngine *TheLuaScriptEngine;
class ScriptEngine; extern ScriptEngine *TheScriptEngine;
class VictoryConditionsInterface; extern VictoryConditionsInterface *TheVictoryConditions;
class GameLogic; extern GameLogic *TheGameLogic;
extern "C" bool __identifier("?g012F08A0@@3URva0038C1E0@@A");
#define g_aiTargetDispatchSuppressed __identifier("?g012F08A0@@3URva0038C1E0@@A")
class LargeGroupAudio; extern LargeGroupAudio *TheLargeGroupAudio;
class Display; extern Display *TheDisplay;
class GameClient; extern GameClient *TheGameClient;
class InGameUI; extern InGameUI *TheInGameUI;
extern "C" void *__identifier("?TheTacticalView@@3PAVView@@A");
#define TheTacticalView __identifier("?TheTacticalView@@3PAVView@@A")
class WindowManager; extern WindowManager *g_rva012F19E8WindowManager;
class GameWindowManager; extern GameWindowManager *TheWindowManager;
class GameWindowTransitionsHandler; extern GameWindowTransitionsHandler *TheTransitionHandler;
class ControlBar; extern ControlBar *TheControlBar;
class Shell; extern Shell *TheShell;
class AptPalantir; extern AptPalantir *TheAptPalantir;
class Mouse; extern Mouse *TheMouse;
class ParticleSystemManager; extern ParticleSystemManager *TheParticleSystemManager;
class TerrainVisual; extern TerrainVisual *TheTerrainVisual;
class LivingWorldManager; extern LivingWorldManager *TheLivingWorldManager;
class GameInfo; extern GameInfo *TheGameInfo;
class SkirmishGameInfo; extern SkirmishGameInfo *TheSkirmishGameInfo;
class GameSpyStagingRoom; extern GameSpyStagingRoom *TheGameSpyGame;
class GameSpyBuddyMessageQueueInterface; extern GameSpyBuddyMessageQueueInterface *TheGameSpyBuddyMessageQueue;
class NetworkInterface; extern NetworkInterface *TheNetwork;
class LANAPI; extern LANAPI *TheLAN;
class Rva009EB960; extern Rva009EB960 *Rva0134FAA0;

#define VS(n) virtual void slot##n()=0;
#define VS16(h) VS(h##0) VS(h##1) VS(h##2) VS(h##3) VS(h##4) VS(h##5) VS(h##6) VS(h##7) VS(h##8) VS(h##9) VS(h##A) VS(h##B) VS(h##C) VS(h##D) VS(h##E) VS(h##F)
struct Virtual00394260_178 {
VS16(00) VS16(01) VS16(02) VS16(03) VS16(04) VS(050) VS(051) VS(052) VS(053) VS(054) VS(055) VS(056) VS(057) VS(058) VS(059) VS(05A) VS(05B) VS(05C) VS(05D) virtual void invoke()=0;
};
#define V178(self) (((Virtual00394260_178*)(self))->invoke())
struct Virtual00394260_014 {
VS(000) VS(001) VS(002) VS(003) VS(004) virtual void invoke()=0;
};
#define V014(self) (((Virtual00394260_014*)(self))->invoke())
struct Virtual00394260_020 {
VS(000) VS(001) VS(002) VS(003) VS(004) VS(005) VS(006) VS(007) virtual void invoke()=0;
};
#define V020(self) (((Virtual00394260_020*)(self))->invoke())
struct Virtual00394260_004i {
VS(000) virtual void invoke(int)=0;
};
#define V004i(self, a0) (((Virtual00394260_004i*)(self))->invoke(a0))
struct Virtual00394260_010 {
VS(000) VS(001) VS(002) VS(003) virtual void invoke()=0;
};
#define V010(self) (((Virtual00394260_010*)(self))->invoke())
struct Virtual00394260_0C0p {
VS16(00) VS16(01) VS16(02) virtual void* invoke()=0;
};
#define V0C0p(self) (((Virtual00394260_0C0p*)(self))->invoke())
struct Virtual00394260_000i {
virtual void invoke(int)=0;
};
#define V000i(self, a0) (((Virtual00394260_000i*)(self))->invoke(a0))
struct Virtual00394260_008p {
VS(000) VS(001) virtual void invoke(void*)=0;
};
#define V008p(self, a0) (((Virtual00394260_008p*)(self))->invoke(a0))
struct Virtual00394260_010map {
VS(000) VS(001) VS(002) VS(003) virtual void invoke(AsciiString, void*, bool, bool)=0;
};
#define V010map(self, a0, a1, a2, a3) (((Virtual00394260_010map*)(self))->invoke(a0, a1, a2, a3))
struct Virtual00394260_03Cb {
VS(000) VS(001) VS(002) VS(003) VS(004) VS(005) VS(006) VS(007) VS(008) VS(009) VS(00A) VS(00B) VS(00C) VS(00D) VS(00E) virtual bool invoke()=0;
};
#define V03Cb(self) (((Virtual00394260_03Cb*)(self))->invoke())
struct Virtual00394260_024 {
VS(000) VS(001) VS(002) VS(003) VS(004) VS(005) VS(006) VS(007) VS(008) virtual void invoke()=0;
};
#define V024(self) (((Virtual00394260_024*)(self))->invoke())
struct Virtual00394260_018p {
VS(000) VS(001) VS(002) VS(003) VS(004) VS(005) virtual void invoke(void*)=0;
};
#define V018p(self, a0) (((Virtual00394260_018p*)(self))->invoke(a0))
struct Virtual00394260_030 {
VS(000) VS(001) VS(002) VS(003) VS(004) VS(005) VS(006) VS(007) VS(008) VS(009) VS(00A) VS(00B) virtual void invoke()=0;
};
#define V030(self) (((Virtual00394260_030*)(self))->invoke())
struct Virtual00394260_020p {
VS(000) VS(001) VS(002) VS(003) VS(004) VS(005) VS(006) VS(007) virtual void invoke(void*)=0;
};
#define V020p(self, a0) (((Virtual00394260_020p*)(self))->invoke(a0))
struct Virtual00394260_158p {
VS16(00) VS16(01) VS16(02) VS16(03) VS16(04) VS(050) VS(051) VS(052) VS(053) VS(054) VS(055) virtual void invoke(void*)=0;
};
#define V158p(self, a0) (((Virtual00394260_158p*)(self))->invoke(a0))
struct Virtual00394260_014i {
VS(000) VS(001) VS(002) VS(003) VS(004) virtual void invoke(int)=0;
};
#define V014i(self, a0) (((Virtual00394260_014i*)(self))->invoke(a0))
struct Virtual00394260_014b {
VS(000) VS(001) VS(002) VS(003) VS(004) virtual void invoke(bool)=0;
};
#define V014b(self, a0) (((Virtual00394260_014b*)(self))->invoke(a0))
struct Virtual00394260_010p {
VS(000) VS(001) VS(002) VS(003) virtual void invoke(void*)=0;
};
#define V010p(self, a0) (((Virtual00394260_010p*)(self))->invoke(a0))
struct Virtual00394260_038 {
VS(000) VS(001) VS(002) VS(003) VS(004) VS(005) VS(006) VS(007) VS(008) VS(009) VS(00A) VS(00B) VS(00C) VS(00D) virtual void invoke()=0;
};
#define V038(self) (((Virtual00394260_038*)(self))->invoke())
struct Virtual00394260_018 {
VS(000) VS(001) VS(002) VS(003) VS(004) VS(005) virtual void invoke()=0;
};
#define V018(self) (((Virtual00394260_018*)(self))->invoke())
struct Virtual00394260_110 {
VS16(00) VS16(01) VS16(02) VS16(03) VS(040) VS(041) VS(042) VS(043) virtual void invoke()=0;
};
#define V110(self) (((Virtual00394260_110*)(self))->invoke())
struct Virtual00394260_138 {
VS16(00) VS16(01) VS16(02) VS16(03) VS(040) VS(041) VS(042) VS(043) VS(044) VS(045) VS(046) VS(047) VS(048) VS(049) VS(04A) VS(04B) VS(04C) VS(04D) virtual void invoke()=0;
};
#define V138(self) (((Virtual00394260_138*)(self))->invoke())
struct Virtual00394260_058 {
VS16(00) VS(010) VS(011) VS(012) VS(013) VS(014) VS(015) virtual void invoke()=0;
};
#define V058(self) (((Virtual00394260_058*)(self))->invoke())
struct Virtual00394260_0C4look {
VS16(00) VS16(01) VS16(02) VS(030) virtual void invoke(Coord00394260*, int, int, bool)=0;
};
#define V0C4look(self, a0, a1, a2, a3) (((Virtual00394260_0C4look*)(self))->invoke(a0, a1, a2, a3))
struct Virtual00394260_028 {
VS(000) VS(001) VS(002) VS(003) VS(004) VS(005) VS(006) VS(007) VS(008) VS(009) virtual void invoke()=0;
};
#define V028(self) (((Virtual00394260_028*)(self))->invoke())
struct Virtual00394260_074 {
VS16(00) VS(010) VS(011) VS(012) VS(013) VS(014) VS(015) VS(016) VS(017) VS(018) VS(019) VS(01A) VS(01B) VS(01C) virtual void invoke()=0;
};
#define V074(self) (((Virtual00394260_074*)(self))->invoke())
struct Virtual00394260_024i {
VS(000) VS(001) VS(002) VS(003) VS(004) VS(005) VS(006) VS(007) VS(008) virtual void invoke(int)=0;
};
#define V024i(self, a0) (((Virtual00394260_024i*)(self))->invoke(a0))
struct Virtual00394260_010i {
VS(000) VS(001) VS(002) VS(003) virtual void invoke(int)=0;
};
#define V010i(self, a0) (((Virtual00394260_010i*)(self))->invoke(a0))
struct Virtual00394260_140b {
VS16(00) VS16(01) VS16(02) VS16(03) VS16(04) virtual void invoke(bool)=0;
};
#define V140b(self, a0) (((Virtual00394260_140b*)(self))->invoke(a0))
struct Virtual00394260_07Cp {
VS16(00) VS(010) VS(011) VS(012) VS(013) VS(014) VS(015) VS(016) VS(017) VS(018) VS(019) VS(01A) VS(01B) VS(01C) VS(01D) VS(01E) virtual void* invoke()=0;
};
#define V07Cp(self) (((Virtual00394260_07Cp*)(self))->invoke())
struct Virtual00394260_040 {
VS16(00) virtual void invoke()=0;
};
#define V040(self) (((Virtual00394260_040*)(self))->invoke())
struct Virtual00394260_1C8b {
VS16(00) VS16(01) VS16(02) VS16(03) VS16(04) VS16(05) VS16(06) VS(070) VS(071) virtual bool invoke()=0;
};
#define V1C8b(self) (((Virtual00394260_1C8b*)(self))->invoke())
struct Virtual00394260_1CC {
VS16(00) VS16(01) VS16(02) VS16(03) VS16(04) VS16(05) VS16(06) VS(070) VS(071) VS(072) virtual void invoke(int, int, int, bool)=0;
};
#define V1CC(self, a0, a1, a2, a3) (((Virtual00394260_1CC*)(self))->invoke(a0, a1, a2, a3))
struct Virtual00394260_0F0b {
VS16(00) VS16(01) VS16(02) VS(030) VS(031) VS(032) VS(033) VS(034) VS(035) VS(036) VS(037) VS(038) VS(039) VS(03A) VS(03B) virtual bool invoke()=0;
};
#define V0F0b(self) (((Virtual00394260_0F0b*)(self))->invoke())
struct Virtual00394260_014bret {
VS(000) VS(001) VS(002) VS(003) VS(004) virtual bool invoke()=0;
};
#define V014bret(self) (((Virtual00394260_014bret*)(self))->invoke())
struct Virtual00394260_0D8 {
VS16(00) VS16(01) VS16(02) VS(030) VS(031) VS(032) VS(033) VS(034) VS(035) virtual void invoke(int, bool)=0;
};
#define V0D8(self, a0, a1) (((Virtual00394260_0D8*)(self))->invoke(a0, a1))
struct Virtual00394260_028p {
VS(000) VS(001) VS(002) VS(003) VS(004) VS(005) VS(006) VS(007) VS(008) VS(009) virtual void* invoke()=0;
};
#define V028p(self) (((Virtual00394260_028p*)(self))->invoke())
#undef VS
#undef VS16
extern void j_0003713C();
typedef void (Receiver00394260::*PM_D0003713C)();
static __forceinline PM_D0003713C D0003713C_pm() { union { void (*entry)(); PM_D0003713C member; } call; call.entry=j_0003713C; return call.member; }
#define D0003713C(self) ((((Receiver00394260*)(self))->*D0003713C_pm())())
extern "C" void __identifier("??1OptionPreferences@@UAE@XZ")() throw(...);
typedef void (Receiver00394260::*PM_D00001307)();
static __forceinline PM_D00001307 D00001307_pm() { union { void (*entry)(); PM_D00001307 member; } call; call.entry=__identifier("??1OptionPreferences@@UAE@XZ"); return call.member; }
#define D00001307(self) ((((Receiver00394260*)(self))->*D00001307_pm())())
extern "C" void __identifier("??A?$map@VAsciiString@@V1@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@V1@@_STL@@@3@@_STL@@QAEAAVAsciiString@@ABV2@@Z")() throw(...);
typedef AsciiString* (Receiver00394260::*PM_D0003E6DA)(const AsciiString&);
static __forceinline PM_D0003E6DA D0003E6DA_pm() { union { void (*entry)(); PM_D0003E6DA member; } call; call.entry=__identifier("??A?$map@VAsciiString@@V1@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@V1@@_STL@@@3@@_STL@@QAEAAVAsciiString@@ABV2@@Z"); return call.member; }
#define D0003E6DA(self, a0) ((((Receiver00394260*)(self))->*D0003E6DA_pm())(a0))
extern "C" void __identifier("?write@UserPreferences@@UAE_NXZ")() throw(...);
typedef bool (Receiver00394260::*PM_D00030495)();
static __forceinline PM_D00030495 D00030495_pm() { union { void (*entry)(); PM_D00030495 member; } call; call.entry=__identifier("?write@UserPreferences@@UAE_NXZ"); return call.member; }
#define D00030495(self) ((((Receiver00394260*)(self))->*D00030495_pm())())
extern "C" void __identifier("?suppressTimeouts@Watchdog@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D0003F7B5)();
static __forceinline PM_D0003F7B5 D0003F7B5_pm() { union { void (*entry)(); PM_D0003F7B5 member; } call; call.entry=__identifier("?suppressTimeouts@Watchdog@@QAEXXZ"); return call.member; }
#define D0003F7B5(self) ((((Receiver00394260*)(self))->*D0003F7B5_pm())())
extern "C" void __identifier("?resumeTimeouts@Watchdog@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D00030071)();
static __forceinline PM_D00030071 D00030071_pm() { union { void (*entry)(); PM_D00030071 member; } call; call.entry=__identifier("?resumeTimeouts@Watchdog@@QAEXXZ"); return call.member; }
#define D00030071(self) ((((Receiver00394260*)(self))->*D00030071_pm())())
extern "C" void __identifier("?_bfme_setEngineVisibility@Mouse@@QAEX_N@Z")() throw(...);
typedef void (Receiver00394260::*PM_D0003D578)(bool);
static __forceinline PM_D0003D578 D0003D578_pm() { union { void (*entry)(); PM_D0003D578 member; } call; call.entry=__identifier("?_bfme_setEngineVisibility@Mouse@@QAEX_N@Z"); return call.member; }
#define D0003D578(self, a0) ((((Receiver00394260*)(self))->*D0003D578_pm())(a0))
extern "C" void __identifier("?update@Rva0048B0E0TransitionHandler@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D0002518A)();
static __forceinline PM_D0002518A D0002518A_pm() { union { void (*entry)(); PM_D0002518A member; } call; call.entry=__identifier("?update@Rva0048B0E0TransitionHandler@@QAEXXZ"); return call.member; }
#define D0002518A(self) ((((Receiver00394260*)(self))->*D0002518A_pm())())
extern "C" void __identifier("?setPristineMapName@GameState@@QAEXVAsciiString@@@Z")() throw(...);
typedef void (Receiver00394260::*PM_D0002A0DB)(AsciiString);
static __forceinline PM_D0002A0DB D0002A0DB_pm() { union { void (*entry)(); PM_D0002A0DB member; } call; call.entry=__identifier("?setPristineMapName@GameState@@QAEXVAsciiString@@@Z"); return call.member; }
#define D0002A0DB(self, a0) ((((Receiver00394260*)(self))->*D0002A0DB_pm())(a0))
extern "C" void __identifier("?isInSaveDirectory@GameState@@QBE_NABVAsciiString@@@Z")() throw(...);
typedef bool (Receiver00394260::*PM_D00023F9C)(const AsciiString&);
static __forceinline PM_D00023F9C D00023F9C_pm() { union { void (*entry)(); PM_D00023F9C member; } call; call.entry=__identifier("?isInSaveDirectory@GameState@@QBE_NABVAsciiString@@@Z"); return call.member; }
#define D00023F9C(self, a0) ((((Receiver00394260*)(self))->*D00023F9C_pm())(a0))
extern "C" void __identifier("?setDefaults@GameLogic@@QAEX_N@Z")() throw(...);
typedef void (Receiver00394260::*PM_D00024893)(bool);
static __forceinline PM_D00024893 D00024893_pm() { union { void (*entry)(); PM_D00024893 member; } call; call.entry=__identifier("?setDefaults@GameLogic@@QAEX_N@Z"); return call.member; }
#define D00024893(self, a0) ((((Receiver00394260*)(self))->*D00024893_pm())(a0))
extern "C" void __identifier("?getMode@RecorderClass@@QAE?AW4RecorderModeType@@XZ")() throw(...);
typedef int (Receiver00394260::*PM_D00043EEB)();
static __forceinline PM_D00043EEB D00043EEB_pm() { union { void (*entry)(); PM_D00043EEB member; } call; call.entry=__identifier("?getMode@RecorderClass@@QAE?AW4RecorderModeType@@XZ"); return call.member; }
#define D00043EEB(self) ((((Receiver00394260*)(self))->*D00043EEB_pm())())
extern "C" void __identifier("?getSlot@GameInfo@@QAEPAVGameSlot@@H@Z")() throw(...);
typedef void* (Receiver00394260::*PM_D0001EC18)(int);
static __forceinline PM_D0001EC18 D0001EC18_pm() { union { void (*entry)(); PM_D0001EC18 member; } call; call.entry=__identifier("?getSlot@GameInfo@@QAEPAVGameSlot@@H@Z"); return call.member; }
#define D0001EC18(self, a0) ((((Receiver00394260*)(self))->*D0001EC18_pm())(a0))
extern "C" void __identifier("?saveOffOriginalInfo@GameSlot@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D000324CA)();
static __forceinline PM_D000324CA D000324CA_pm() { union { void (*entry)(); PM_D000324CA member; } call; call.entry=__identifier("?saveOffOriginalInfo@GameSlot@@QAEXXZ"); return call.member; }
#define D000324CA(self) ((((Receiver00394260*)(self))->*D000324CA_pm())())
extern "C" void __identifier("?isAI@GameSlot@@QBE_NXZ")() throw(...);
typedef bool (Receiver00394260::*PM_D000422DF)();
static __forceinline PM_D000422DF D000422DF_pm() { union { void (*entry)(); PM_D000422DF member; } call; call.entry=__identifier("?isAI@GameSlot@@QBE_NXZ"); return call.member; }
#define D000422DF(self) ((((Receiver00394260*)(self))->*D000422DF_pm())())
extern "C" void __identifier("?getLoadScreen@GameLogic@@AAEPAVLoadScreen@@_N@Z")() throw(...);
typedef void* (Receiver00394260::*PM_D00018D3B)(bool);
static __forceinline PM_D00018D3B D00018D3B_pm() { union { void (*entry)(); PM_D00018D3B member; } call; call.entry=__identifier("?getLoadScreen@GameLogic@@AAEPAVLoadScreen@@_N@Z"); return call.member; }
#define D00018D3B(self, a0) ((((Receiver00394260*)(self))->*D00018D3B_pm())(a0))
extern "C" void __identifier("?loadMapINI@GameLogic@@QAEXVAsciiString@@@Z")() throw(...);
typedef void (Receiver00394260::*PM_D00034644)(AsciiString);
static __forceinline PM_D00034644 D00034644_pm() { union { void (*entry)(); PM_D00034644 member; } call; call.entry=__identifier("?loadMapINI@GameLogic@@QAEXVAsciiString@@@Z"); return call.member; }
#define D00034644(self, a0) ((((Receiver00394260*)(self))->*D00034644_pm())(a0))
extern "C" void __identifier("?rva002ECF40@LuaScriptEngine@@QAEXABVAsciiString@@@Z")() throw(...);
typedef void (Receiver00394260::*PM_D00022697)(const AsciiString*);
static __forceinline PM_D00022697 D00022697_pm() { union { void (*entry)(); PM_D00022697 member; } call; call.entry=__identifier("?rva002ECF40@LuaScriptEngine@@QAEXABVAsciiString@@@Z"); return call.member; }
#define D00022697(self, a0) ((((Receiver00394260*)(self))->*D00022697_pm())(a0))
extern "C" void __identifier("??0CachedFileInputStream@@QAE@XZ")() throw(...);
typedef void (Receiver00394260::*PM_D0004B344)();
static __forceinline PM_D0004B344 D0004B344_pm() { union { void (*entry)(); PM_D0004B344 member; } call; call.entry=__identifier("??0CachedFileInputStream@@QAE@XZ"); return call.member; }
#define D0004B344(self) ((((Receiver00394260*)(self))->*D0004B344_pm())())
extern "C" void __identifier("?open@CachedFileInputStream@@QAE_NVAsciiString@@@Z")() throw(...);
typedef bool (Receiver00394260::*PM_D0004AAB1)(AsciiString);
static __forceinline PM_D0004AAB1 D0004AAB1_pm() { union { void (*entry)(); PM_D0004AAB1 member; } call; call.entry=__identifier("?open@CachedFileInputStream@@QAE_NVAsciiString@@@Z"); return call.member; }
#define D0004AAB1(self, a0) ((((Receiver00394260*)(self))->*D0004AAB1_pm())(a0))
extern "C" void __identifier("??0Rva00490350Derived@@QAE@HH@Z")() throw(...);
typedef void (Receiver00394260::*PM_D00049800)(int, int);
static __forceinline PM_D00049800 D00049800_pm() { union { void (*entry)(); PM_D00049800 member; } call; call.entry=__identifier("??0Rva00490350Derived@@QAE@HH@Z"); return call.member; }
#define D00049800(self, a0, a1) ((((Receiver00394260*)(self))->*D00049800_pm())(a0, a1))
extern "C" void __identifier("??1Rva00490350Derived@@UAE@XZ")() throw(...);
typedef void (Receiver00394260::*PM_D0001372D)();
static __forceinline PM_D0001372D D0001372D_pm() { union { void (*entry)(); PM_D0001372D member; } call; call.entry=__identifier("??1Rva00490350Derived@@UAE@XZ"); return call.member; }
#define D0001372D(self) ((((Receiver00394260*)(self))->*D0001372D_pm())())
extern "C" void __identifier("??1CachedFileInputStream@@QAE@XZ")() throw(...);
typedef void (Receiver00394260::*PM_D0000512D)();
static __forceinline PM_D0000512D D0000512D_pm() { union { void (*entry)(); PM_D0000512D member; } call; call.entry=__identifier("??1CachedFileInputStream@@QAE@XZ"); return call.member; }
#define D0000512D(self) ((((Receiver00394260*)(self))->*D0000512D_pm())())
extern "C" void __identifier("??1Rva00199180Owner@@QAE@XZ")() throw(...);
typedef void (Receiver00394260::*PM_D00003D5F)();
static __forceinline PM_D00003D5F D00003D5F_pm() { union { void (*entry)(); PM_D00003D5F member; } call; call.entry=__identifier("??1Rva00199180Owner@@QAE@XZ"); return call.member; }
#define D00003D5F(self) ((((Receiver00394260*)(self))->*D00003D5F_pm())())
extern "C" void __identifier("?loadAmbientLightMap@GameLogic@@QAEXVAsciiString@@@Z")() throw(...);
typedef void (Receiver00394260::*PM_D000015F0)(AsciiString);
static __forceinline PM_D000015F0 D000015F0_pm() { union { void (*entry)(); PM_D000015F0 member; } call; call.entry=__identifier("?loadAmbientLightMap@GameLogic@@QAEXVAsciiString@@@Z"); return call.member; }
#define D000015F0(self, a0) ((((Receiver00394260*)(self))->*D000015F0_pm())(a0))
extern "C" void __identifier("?bfmeRelease@BfmeIndexedNodesFM@@QAEXH@Z")() throw(...);
typedef void (Receiver00394260::*PM_D0000FDF8)(int);
static __forceinline PM_D0000FDF8 D0000FDF8_pm() { union { void (*entry)(); PM_D0000FDF8 member; } call; call.entry=__identifier("?bfmeRelease@BfmeIndexedNodesFM@@QAEXH@Z"); return call.member; }
#define D0000FDF8(self, a0) ((((Receiver00394260*)(self))->*D0000FDF8_pm())(a0))
extern "C" void __identifier("?prepareForMP_or_Skirmish@SidesList@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D00028155)();
static __forceinline PM_D00028155 D00028155_pm() { union { void (*entry)(); PM_D00028155 member; } call; call.entry=__identifier("?prepareForMP_or_Skirmish@SidesList@@QAEXXZ"); return call.member; }
#define D00028155(self) ((((Receiver00394260*)(self))->*D00028155_pm())())
extern "C" void __identifier("?CreateMPPlayers@GameLogic@@QAEXURva00392D00SkirmishFlag@@H@Z")() throw(...);
typedef void (Receiver00394260::*Member000298E3)(Encoded00394260, int);
static __forceinline Member000298E3 member000298E3() { union { void(*entry)();Member000298E3 member; } c; c.entry=__identifier("?CreateMPPlayers@GameLogic@@QAEXURva00392D00SkirmishFlag@@H@Z");return c.member; }
#define D000298E3(self ,a0, a1) ((((Receiver00394260*)(self))->*member000298E3())(a0, a1))
extern "C" void __identifier("?dup_003865b0@@YAXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D00046254)();
static __forceinline PM_D00046254 D00046254_pm() { union { void (*entry)(); PM_D00046254 member; } call; call.entry=__identifier("?dup_003865b0@@YAXXZ"); return call.member; }
#define D00046254(self) ((((Receiver00394260*)(self))->*D00046254_pm())())
extern "C" void __identifier("?addMusicScriptReference@SidesList@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D00024B36)();
static __forceinline PM_D00024B36 D00024B36_pm() { union { void (*entry)(); PM_D00024B36 member; } call; call.entry=__identifier("?addMusicScriptReference@SidesList@@QAEXXZ"); return call.member; }
#define D00024B36(self) ((((Receiver00394260*)(self))->*D00024B36_pm())())
extern "C" void __identifier("?run@Rva003D2EE0@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D00035C56)();
static __forceinline PM_D00035C56 D00035C56_pm() { union { void (*entry)(); PM_D00035C56 member; } call; call.entry=__identifier("?run@Rva003D2EE0@@QAEXXZ"); return call.member; }
#define D00035C56(self) ((((Receiver00394260*)(self))->*D00035C56_pm())())
extern "C" void __identifier("?NewMap@Pathfinder@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D0004AE4E)();
static __forceinline PM_D0004AE4E D0004AE4E_pm() { union { void (*entry)(); PM_D0004AE4E member; } call; call.entry=__identifier("?NewMap@Pathfinder@@QAEXXZ"); return call.member; }
#define D0004AE4E(self) ((((Receiver00394260*)(self))->*D0004AE4E_pm())())
extern "C" void __identifier("?createBridgeObjectsRva003916F0@GameLogic@@QAEX_N@Z")() throw(...);
typedef void (Receiver00394260::*PM_D0002835D)(bool);
static __forceinline PM_D0002835D D0002835D_pm() { union { void (*entry)(); PM_D0002835D member; } call; call.entry=__identifier("?createBridgeObjectsRva003916F0@GameLogic@@QAEX_N@Z"); return call.member; }
#define D0002835D(self, a0) ((((Receiver00394260*)(self))->*D0002835D_pm())(a0))
extern "C" void __identifier("?nameToKey@NameKeyGenerator@@QAE?AW4NameKeyType@@PBD@Z")() throw(...);
typedef int (Receiver00394260::*PM_D0003ADD7)(const char*);
static __forceinline PM_D0003ADD7 D0003ADD7_pm() { union { void (*entry)(); PM_D0003ADD7 member; } call; call.entry=__identifier("?nameToKey@NameKeyGenerator@@QAE?AW4NameKeyType@@PBD@Z"); return call.member; }
#define D0003ADD7(self, a0) ((((Receiver00394260*)(self))->*D0003ADD7_pm())(a0))
extern "C" void __identifier("?findPlayerWithNameKey@PlayerList@@QAEPAVPlayer@@W4NameKeyType@@@Z")() throw(...);
typedef void* (Receiver00394260::*PM_D0002F586)(int);
static __forceinline PM_D0002F586 D0002F586_pm() { union { void (*entry)(); PM_D0002F586 member; } call; call.entry=__identifier("?findPlayerWithNameKey@PlayerList@@QAEPAVPlayer@@W4NameKeyType@@@Z"); return call.member; }
#define D0002F586(self, a0) ((((Receiver00394260*)(self))->*D0002F586_pm())(a0))
extern "C" void __identifier("?isOccupied@GameSlot@@QBE_NXZ")() throw(...);
typedef bool (Receiver00394260::*PM_D00040593)();
static __forceinline PM_D00040593 D00040593_pm() { union { void (*entry)(); PM_D00040593 member; } call; call.entry=__identifier("?isOccupied@GameSlot@@QBE_NXZ"); return call.member; }
#define D00040593(self) ((((Receiver00394260*)(self))->*D00040593_pm())())
extern "C" void __identifier("?bfmeGo932A@BfmeThing932A@@QAEPAUBfmeSlotJA@@XZ")() throw(...);
typedef void* (Receiver00394260::*PM_D00012814)();
static __forceinline PM_D00012814 D00012814_pm() { union { void (*entry)(); PM_D00012814 member; } call; call.entry=__identifier("?bfmeGo932A@BfmeThing932A@@QAEPAUBfmeSlotJA@@XZ"); return call.member; }
#define D00012814(self) ((((Receiver00394260*)(self))->*D00012814_pm())())
extern "C" void __identifier("?bfmeGoBWF@BfmeThingBWF@@QAEPAVBfmeRetBWF@@XZ")() throw(...);
typedef Coord00394260* (Receiver00394260::*PM_D0001325A)();
static __forceinline PM_D0001325A D0001325A_pm() { union { void (*entry)(); PM_D0001325A member; } call; call.entry=__identifier("?bfmeGoBWF@BfmeThingBWF@@QAEPAVBfmeRetBWF@@XZ"); return call.member; }
#define D0001325A(self) ((((Receiver00394260*)(self))->*D0001325A_pm())())
extern "C" void __identifier("?placeAt001AD080@Rva001AD080TerrainLogic@@QAEXPBVThingTemplate@@PBUCoord3D@@PBVMatrix3D@@M@Z")() throw(...);
typedef void (Receiver00394260::*PM_D000364AD)(void*, Coord00394260*, Matrix00394260*, float);
static __forceinline PM_D000364AD D000364AD_pm() { union { void (*entry)(); PM_D000364AD member; } call; call.entry=__identifier("?placeAt001AD080@Rva001AD080TerrainLogic@@QAEXPBVThingTemplate@@PBUCoord3D@@PBVMatrix3D@@M@Z"); return call.member; }
#define D000364AD(self, a0, a1, a2, a3) ((((Receiver00394260*)(self))->*D000364AD_pm())(a0, a1, a2, a3))
extern "C" void __identifier("?Rva001A7A90AddShrub@@YGXPBVThingTemplate@@PBUCoord3D@@MM@Z")() throw(...);
typedef void (Receiver00394260::*PM_D000050C9)(void*, Coord00394260*, Matrix00394260*, float);
static __forceinline PM_D000050C9 D000050C9_pm() { union { void (*entry)(); PM_D000050C9 member; } call; call.entry=__identifier("?Rva001A7A90AddShrub@@YGXPBVThingTemplate@@PBUCoord3D@@MM@Z"); return call.member; }
#define D000050C9(self, a0, a1, a2, a3) ((((Receiver00394260*)(self))->*D000050C9_pm())(a0, a1, a2, a3))
extern "C" void __identifier("?rva0038F7B0@GameLogic@@QAEXPAUObjectMapVector@@PBW4KindOfType@@1_N@Z")() throw(...);
typedef void (Receiver00394260::*PM_D0001FD39)(ObjectMapVector00394260*, int*, bool, bool);
static __forceinline PM_D0001FD39 D0001FD39_pm() { union { void (*entry)(); PM_D0001FD39 member; } call; call.entry=__identifier("?rva0038F7B0@GameLogic@@QAEXPAUObjectMapVector@@PBW4KindOfType@@1_N@Z"); return call.member; }
#define D0001FD39(self, a0, a1, a2, a3) ((((Receiver00394260*)(self))->*D0001FD39_pm())(a0, a1, a2, a3))
extern "C" void __identifier("?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z")() throw(...);
typedef void* (Receiver00394260::*PM_D00028560)(const AsciiString&);
static __forceinline PM_D00028560 D00028560_pm() { union { void (*entry)(); PM_D00028560 member; } call; call.entry=__identifier("?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z"); return call.member; }
#define D00028560(self, a0) ((((Receiver00394260*)(self))->*D00028560_pm())(a0))
extern "C" void __identifier("?rva00144DC0@ThingTemplate@@QAEXAAVAssetList@@PAX@Z")() throw(...);
typedef void (Receiver00394260::*PM_D00017A12)(AssetList00394260*, bool*);
static __forceinline PM_D00017A12 D00017A12_pm() { union { void (*entry)(); PM_D00017A12 member; } call; call.entry=__identifier("?rva00144DC0@ThingTemplate@@QAEXAAVAssetList@@PAX@Z"); return call.member; }
#define D00017A12(self, a0, a1) ((((Receiver00394260*)(self))->*D00017A12_pm())(a0, a1))
extern "C" void __identifier("?newObject@ThingFactory@@QAEPAVObject@@PBVThingTemplate@@PAVTeam@@ABV?$BitFlags@$0FG@@@I@Z")() throw(...);
typedef void* (Receiver00394260::*PM_D0004494A)(void*, void*, const Flags00394260&, unsigned);
static __forceinline PM_D0004494A D0004494A_pm() { union { void (*entry)(); PM_D0004494A member; } call; call.entry=__identifier("?newObject@ThingFactory@@QAEPAVObject@@PBVThingTemplate@@PAVTeam@@ABV?$BitFlags@$0FG@@@I@Z"); return call.member; }
#define D0004494A(self, a0, a1, a2, a3) ((((Receiver00394260*)(self))->*D0004494A_pm())(a0, a1, a2, a3))
extern "C" void __identifier("?setID@Drawable@@QAEXW4DrawableID@@@Z")() throw(...);
typedef void (Receiver00394260::*PM_D00005A7E)(unsigned);
static __forceinline PM_D00005A7E D00005A7E_pm() { union { void (*entry)(); PM_D00005A7E member; } call; call.entry=__identifier("?setID@Drawable@@QAEXW4DrawableID@@@Z"); return call.member; }
#define D00005A7E(self, a0) ((((Receiver00394260*)(self))->*D00005A7E_pm())(a0))
extern "C" void __identifier("?onLevelStart@Object@@QAEXPAVDict@@@Z")() throw(...);
typedef void (Receiver00394260::*PM_D000017A8)(void*);
static __forceinline PM_D000017A8 D000017A8_pm() { union { void (*entry)(); PM_D000017A8 member; } call; call.entry=__identifier("?onLevelStart@Object@@QAEXPAVDict@@@Z"); return call.member; }
#define D000017A8(self, a0) ((((Receiver00394260*)(self))->*D000017A8_pm())(a0))
extern "C" void __identifier("?findPlayerTemplate@PlayerTemplateStore@@QBEPBVPlayerTemplate@@W4NameKeyType@@@Z")() throw(...);
typedef void* (Receiver00394260::*PM_D0002CD8B)(int);
static __forceinline PM_D0002CD8B D0002CD8B_pm() { union { void (*entry)(); PM_D0002CD8B member; } call; call.entry=__identifier("?findPlayerTemplate@PlayerTemplateStore@@QBEPBVPlayerTemplate@@W4NameKeyType@@@Z"); return call.member; }
#define D0002CD8B(self, a0) ((((Receiver00394260*)(self))->*D0002CD8B_pm())(a0))
extern "C" void __identifier("?getNthPlayerTemplate@PlayerTemplateStore@@QBEPBVPlayerTemplate@@H@Z")() throw(...);
typedef void* (Receiver00394260::*PM_D00037BD2)(int);
static __forceinline PM_D00037BD2 D00037BD2_pm() { union { void (*entry)(); PM_D00037BD2 member; } call; call.entry=__identifier("?getNthPlayerTemplate@PlayerTemplateStore@@QBEPBVPlayerTemplate@@H@Z"); return call.member; }
#define D00037BD2(self, a0) ((((Receiver00394260*)(self))->*D00037BD2_pm())(a0))
extern "C" void __identifier("?rva004A2CB0@ControlBar@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D00002914)();
static __forceinline PM_D00002914 D00002914_pm() { union { void (*entry)(); PM_D00002914 member; } call; call.entry=__identifier("?rva004A2CB0@ControlBar@@QAEXXZ"); return call.member; }
#define D00002914(self) ((((Receiver00394260*)(self))->*D00002914_pm())())
extern "C" void __identifier("?hideCommunicator@ControlBar@@QAEX_N@Z")() throw(...);
typedef void (Receiver00394260::*PM_D00038497)(bool);
static __forceinline PM_D00038497 D00038497_pm() { union { void (*entry)(); PM_D00038497 member; } call; call.entry=__identifier("?hideCommunicator@ControlBar@@QAEX_N@Z"); return call.member; }
#define D00038497(self, a0) ((((Receiver00394260*)(self))->*D00038497_pm())(a0))
extern "C" void __identifier("?initControls@RecorderClass@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D00002A22)();
static __forceinline PM_D00002A22 D00002A22_pm() { union { void (*entry)(); PM_D00002A22 member; } call; call.entry=__identifier("?initControls@RecorderClass@@QAEXXZ"); return call.member; }
#define D00002A22(self) ((((Receiver00394260*)(self))->*D00002A22_pm())())
class NameKeyGenerator { public: AsciiString keyToName(NameKeyType); };
#define D0003EC7A(self,key) (((NameKeyGenerator*)(self))->keyToName((NameKeyType)(key)))
extern "C" void __identifier("?key@StaticNameKey@@QBE?AW4NameKeyType@@XZ")() throw(...);
typedef int (Receiver00394260::*PM_D00009304)();
static __forceinline PM_D00009304 D00009304_pm() { union { void (*entry)(); PM_D00009304 member; } call; call.entry=__identifier("?key@StaticNameKey@@QBE?AW4NameKeyType@@XZ"); return call.member; }
#define D00009304(self) ((((Receiver00394260*)(self))->*D00009304_pm())())
extern "C" void __identifier("?bfmePopulateGameReport@GameLogic@@QAEXPAVGameInfo@@PAH@Z")() throw(...);
typedef void (Receiver00394260::*PM_D00033127)(GameInfo*, int*);
static __forceinline PM_D00033127 D00033127_pm() { union { void (*entry)(); PM_D00033127 member; } call; call.entry=__identifier("?bfmePopulateGameReport@GameLogic@@QAEXPAVGameInfo@@PAH@Z"); return call.member; }
#define D00033127(self, a0, a1) ((((Receiver00394260*)(self))->*D00033127_pm())(a0, a1))
extern "C" void __identifier("?isHuman@GameSlot@@QBE_NXZ")() throw(...);
typedef bool (Receiver00394260::*PM_D000279CB)();
static __forceinline PM_D000279CB D000279CB_pm() { union { void (*entry)(); PM_D000279CB member; } call; call.entry=__identifier("?isHuman@GameSlot@@QBE_NXZ"); return call.member; }
#define D000279CB(self) ((((Receiver00394260*)(self))->*D000279CB_pm())())
extern "C" void __identifier("?addSkillPoints@Player@@QAE_NM_N@Z")() throw(...);
typedef bool (Receiver00394260::*PM_D000380FA)(float, bool);
static __forceinline PM_D000380FA D000380FA_pm() { union { void (*entry)(); PM_D000380FA member; } call; call.entry=__identifier("?addSkillPoints@Player@@QAE_NM_N@Z"); return call.member; }
#define D000380FA(self, a0, a1) ((((Receiver00394260*)(self))->*D000380FA_pm())(a0, a1))
extern "C" void __identifier("?set@Rva000C9870DwordSlot@@QAEXH@Z")() throw(...);
typedef void (Receiver00394260::*PM_D000259CD)(int);
static __forceinline PM_D000259CD D000259CD_pm() { union { void (*entry)(); PM_D000259CD member; } call; call.entry=__identifier("?set@Rva000C9870DwordSlot@@QAEXH@Z"); return call.member; }
#define D000259CD(self, a0) ((((Receiver00394260*)(self))->*D000259CD_pm())(a0))
extern "C" void __identifier("?rva0033CA50@Rva0033CA50Owner@@QAEXPAX0@Z")() throw(...);
typedef void (Receiver00394260::*PM_D0004AABB)(void*, void*);
static __forceinline PM_D0004AABB D0004AABB_pm() { union { void (*entry)(); PM_D0004AABB member; } call; call.entry=__identifier("?rva0033CA50@Rva0033CA50Owner@@QAEXPAX0@Z"); return call.member; }
#define D0004AABB(self, a0, a1) ((((Receiver00394260*)(self))->*D0004AABB_pm())(a0, a1))
extern "C" void __identifier("?checkTimeouts@Rva00383690Owner@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D00008DEB)();
static __forceinline PM_D00008DEB D00008DEB_pm() { union { void (*entry)(); PM_D00008DEB member; } call; call.entry=__identifier("?checkTimeouts@Rva00383690Owner@@QAEXXZ"); return call.member; }
#define D00008DEB(self) ((((Receiver00394260*)(self))->*D00008DEB_pm())())
extern "C" void __identifier("?push@Shell@@QAEXVAsciiString@@_N@Z")() throw(...);
typedef void (Receiver00394260::*Member000339A6)(AsciiString, bool);
static __forceinline Member000339A6 member000339A6() { union { void(*entry)();Member000339A6 member; } c; c.entry=__identifier("?push@Shell@@QAEXVAsciiString@@_N@Z");return c.member; }
#define D000339A6(self ,a0, a1) ((((Receiver00394260*)(self))->*member000339A6())(a0, a1))
extern "C" void __identifier("?top@Shell@@QAEPAVWindowLayout@@XZ")() throw(...);
typedef void* (Receiver00394260::*PM_D0004A336)();
static __forceinline PM_D0004A336 D0004A336_pm() { union { void (*entry)(); PM_D0004A336 member; } call; call.entry=__identifier("?top@Shell@@QAEPAVWindowLayout@@XZ"); return call.member; }
#define D0004A336(self) ((((Receiver00394260*)(self))->*D0004A336_pm())())
extern "C" void __identifier("??0StatsCollector@@QAE@XZ")() throw(...);
typedef void (Receiver00394260::*PM_D0003D406)();
static __forceinline PM_D0003D406 D0003D406_pm() { union { void (*entry)(); PM_D0003D406 member; } call; call.entry=__identifier("??0StatsCollector@@QAE@XZ"); return call.member; }
#define D0003D406(self) ((((Receiver00394260*)(self))->*D0003D406_pm())())
extern "C" void __identifier("?reset@StatsCollector@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D00019F38)();
static __forceinline PM_D00019F38 D00019F38_pm() { union { void (*entry)(); PM_D00019F38 member; } call; call.entry=__identifier("?reset@StatsCollector@@QAEXXZ"); return call.member; }
#define D00019F38(self) ((((Receiver00394260*)(self))->*D00019F38_pm())())
extern "C" void __identifier("?setLocalPlayer@PlayerList@@QAEXPAVPlayer@@@Z")() throw(...);
typedef void (Receiver00394260::*PM_D000466E1)(void*);
static __forceinline PM_D000466E1 D000466E1_pm() { union { void (*entry)(); PM_D000466E1 member; } call; call.entry=__identifier("?setLocalPlayer@PlayerList@@QAEXPAVPlayer@@@Z"); return call.member; }
#define D000466E1(self, a0) ((((Receiver00394260*)(self))->*D000466E1_pm())(a0))
extern "C" void __identifier("?setControlBarSchemeByPlayer@ControlBar@@QAEXPAVPlayer@@@Z")() throw(...);
typedef void (Receiver00394260::*PM_D00019B64)(void*);
static __forceinline PM_D00019B64 D00019B64_pm() { union { void (*entry)(); PM_D00019B64 member; } call; call.entry=__identifier("?setControlBarSchemeByPlayer@ControlBar@@QAEXPAVPlayer@@@Z"); return call.member; }
#define D00019B64(self, a0) ((((Receiver00394260*)(self))->*D00019B64_pm())(a0))
extern "C" void __identifier("?getNthPlayer@PlayerList@@QAEPAVPlayer@@H@Z")() throw(...);
typedef void* (Receiver00394260::*PM_D00044F30)(int);
static __forceinline PM_D00044F30 D00044F30_pm() { union { void (*entry)(); PM_D00044F30 member; } call; call.entry=__identifier("?getNthPlayer@PlayerList@@QAEPAVPlayer@@H@Z"); return call.member; }
#define D00044F30(self, a0) ((((Receiver00394260*)(self))->*D00044F30_pm())(a0))
extern "C" void __identifier("?start@TimingLog003851E0@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D00014B14)();
static __forceinline PM_D00014B14 D00014B14_pm() { union { void (*entry)(); PM_D00014B14 member; } call; call.entry=__identifier("?start@TimingLog003851E0@@QAEXXZ"); return call.member; }
#define D00014B14(self) ((((Receiver00394260*)(self))->*D00014B14_pm())())
extern "C" void __identifier("?isMultiplayer@RecorderClass@@QAE_NXZ")() throw(...);
typedef bool (Receiver00394260::*PM_D0004A7A5)();
static __forceinline PM_D0004A7A5 D0004A7A5_pm() { union { void (*entry)(); PM_D0004A7A5 member; } call; call.entry=__identifier("?isMultiplayer@RecorderClass@@QAE_NXZ"); return call.member; }
#define D0004A7A5(self) ((((Receiver00394260*)(self))->*D0004A7A5_pm())())
extern "C" void __identifier("?isPlayerActive@Player@@QBE_NXZ")() throw(...);
typedef bool (Receiver00394260::*PM_D000179BD)();
static __forceinline PM_D000179BD D000179BD_pm() { union { void (*entry)(); PM_D000179BD member; } call; call.entry=__identifier("?isPlayerActive@Player@@QBE_NXZ"); return call.member; }
#define D000179BD(self) ((((Receiver00394260*)(self))->*D000179BD_pm())())
extern "C" void __identifier("?initSpecialPowershortcutBar@ControlBar@@QAEXPAVPlayer@@@Z")() throw(...);
typedef void (Receiver00394260::*PM_D00031C05)(void*);
static __forceinline PM_D00031C05 D00031C05_pm() { union { void (*entry)(); PM_D00031C05 member; } call; call.entry=__identifier("?initSpecialPowershortcutBar@ControlBar@@QAEXPAVPlayer@@@Z"); return call.member; }
#define D00031C05(self, a0) ((((Receiver00394260*)(self))->*D00031C05_pm())(a0))
extern "C" void __identifier("?bfmeResetVLQ@BfmeOwnVLQ@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D00032B14)();
static __forceinline PM_D00032B14 D00032B14_pm() { union { void (*entry)(); PM_D00032B14 member; } call; call.entry=__identifier("?bfmeResetVLQ@BfmeOwnVLQ@@QAEXXZ"); return call.member; }
#define D00032B14(self) ((((Receiver00394260*)(self))->*D00032B14_pm())())
extern "C" void __identifier("?setGroup@GameWindowTransitionsHandler@@QAEXVAsciiString@@_N@Z")() throw(...);
typedef void (Receiver00394260::*Member00045C28)(AsciiString, bool);
static __forceinline Member00045C28 member00045C28() { union { void(*entry)();Member00045C28 member; } c; c.entry=__identifier("?setGroup@GameWindowTransitionsHandler@@QAEXVAsciiString@@_N@Z");return c.member; }
#define D00045C28(self ,a0, a1) ((((Receiver00394260*)(self))->*member00045C28())(a0, a1))
extern "C" void __identifier("?bfmeTickESH@BfmeHostESH@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D000323E9)();
static __forceinline PM_D000323E9 D000323E9_pm() { union { void (*entry)(); PM_D000323E9 member; } call; call.entry=__identifier("?bfmeTickESH@BfmeHostESH@@QAEXXZ"); return call.member; }
#define D000323E9(self) ((((Receiver00394260*)(self))->*D000323E9_pm())())
extern "C" void __identifier("?isCampaignVictorious@BfmeLivingWorldManager@@QAE_NXZ")() throw(...);
typedef bool (Receiver00394260::*PM_D00041FF1)();
static __forceinline PM_D00041FF1 D00041FF1_pm() { union { void (*entry)(); PM_D00041FF1 member; } call; call.entry=__identifier("?isCampaignVictorious@BfmeLivingWorldManager@@QAE_NXZ"); return call.member; }
#define D00041FF1(self) ((((Receiver00394260*)(self))->*D00041FF1_pm())())
extern "C" void __identifier("?startNewGame@Rva00367810Entries@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D00002E64)();
static __forceinline PM_D00002E64 D00002E64_pm() { union { void (*entry)(); PM_D00002E64 member; } call; call.entry=__identifier("?startNewGame@Rva00367810Entries@@QAEXXZ"); return call.member; }
#define D00002E64(self) ((((Receiver00394260*)(self))->*D00002E64_pm())())
extern "C" void __identifier("?bfmeClearXY@BfmeHostXY@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D0000324C)();
static __forceinline PM_D0000324C D0000324C_pm() { union { void (*entry)(); PM_D0000324C member; } call; call.entry=__identifier("?bfmeClearXY@BfmeHostXY@@QAEXXZ"); return call.member; }
#define D0000324C(self) ((((Receiver00394260*)(self))->*D0000324C_pm())())
extern "C" void __identifier("?closeWindows@GameLogic@@QAEXXZ")() throw(...);
typedef void (Receiver00394260::*PM_D00003486)();
static __forceinline PM_D00003486 D00003486_pm() { union { void (*entry)(); PM_D00003486 member; } call; call.entry=__identifier("?closeWindows@GameLogic@@QAEXXZ"); return call.member; }
#define D00003486(self) ((((Receiver00394260*)(self))->*D00003486_pm())())
extern "C" void __identifier("?isColorTaken@GameInfo@@QBE_NHH@Z")() throw(...);
typedef bool (Receiver00394260::*PM_D00021BC5)(int, int);
static __forceinline PM_D00021BC5 D00021BC5_pm() { union { void (*entry)(); PM_D00021BC5 member; } call; call.entry=__identifier("?isColorTaken@GameInfo@@QBE_NHH@Z"); return call.member; }
#define D00021BC5(self, a0, a1) ((((Receiver00394260*)(self))->*D00021BC5_pm())(a0, a1))

extern void Rva009EBBE0(int); extern void Rva009EBC00(int);
extern void Rva009EBA80(int); extern void Rva009EBAC0(int);
extern void Rva0090F050(); extern void setFPMode();
extern int Rva00389840(int,int);
extern int bfmeForward_009EBB60(); extern int bfmeForward_009EBB40();
extern void populateRandomStartPosition(GameInfo*);
void populateRandomSideAndColor(GameInfo *game);
inline void randomSide00394260(GameInfo *g) { ((void(__cdecl*)(GameInfo*))populateRandomSideAndColor)(g); }
extern void placeNetworkBuildingsForPlayer(int,const class GameSlot*,class Player*,const class PlayerTemplate*);
inline void placeNetwork00394260(int i,void*s,void*p,void*t) { placeNetworkBuildingsForPlayer(i,(GameSlot*)s,(Player*)p,(PlayerTemplate*)t); }
extern void preloadSpellTextures0059A3D0();
class Waypoint; extern Waypoint *Rva00388820_FindWaypointByName(AsciiString);
extern void HideControlBar(bool); extern void ShowControlBar(bool);
class Object;
extern int findAndSelectCommandCenter(Object*,void*);
#define callback0038AE10 findAndSelectCommandCenter
class PlayerIterateObjectsShim { public: void iterateObjects(void(__cdecl*)(Object*,void*),void*) const; };
inline void D0002F1CB(void *p,int(__cdecl*f)(Object*,void*),void *ctx) {
 ((PlayerIterateObjectsShim*)p)->iterateObjects((void(__cdecl*)(Object*,void*))f,ctx);
}
class Gen_008f7390 { public: void m(); };
static __forceinline void initShroud00394260(void *self, Region00394260* a0, float a1) {
union { void (Gen_008f7390::*entry)(); void (Receiver00394260::*member)(Region00394260*, float); } call;
call.entry=&Gen_008f7390::m; (((Receiver00394260*)self)->*call.member)(a0, a1);
}
class Gen_008f7420 { public: void m(); };
static __forceinline void notifyShroud00394260(void *self) {
union { void (Gen_008f7420::*entry)(); void (Receiver00394260::*member)(); } call;
call.entry=&Gen_008f7420::m; (((Receiver00394260*)self)->*call.member)();
}
struct Region3D;
class BfmeTaintManager {
public:
	void rva00880E20(const Region3D *extent, float cellSize);
	void rva00880E30();
};
static __forceinline void initTaint00394260(void *self, Region00394260 *extent, float cellSize) {
	// MSVC 7.1 preserves the later EBX/EDI reload order with a typed member pointer here.
	void (BfmeTaintManager::*call)(const Region3D *, float) = &BfmeTaintManager::rva00880E20;
	(static_cast<BfmeTaintManager *>(self)->*call)(reinterpret_cast<const Region3D *>(extent), cellSize);
}
static __forceinline void resetTaint00394260(void *self) {
	static_cast<BfmeTaintManager *>(self)->rva00880E30();
}
class Gen_009f2640 { public: void m(); };
static __forceinline void initPartition00394260(void *self, Region00394260* a0) {
union { void (Gen_009f2640::*entry)(); void (Receiver00394260::*member)(Region00394260*); } call;
call.entry=&Gen_009f2640::m; (((Receiver00394260*)self)->*call.member)(a0);
}
class PartitionManager { public: void revealMapForPlayer(int); void revealMapForPlayerPermanently(int); };
static __forceinline void revealPermanently00394260(void *self, int a0) {
((PartitionManager*)self)->revealMapForPlayerPermanently(a0);
}

inline void reveal00394260(void *p,int i) { ((PartitionManager*)p)->revealMapForPlayer(i); }
struct Preferences00394260 { char data[0x14]; Preferences00394260() { D0003713C(this); } ~Preferences00394260() { D00001307(this); } };
struct MenuGuard00394260 {
 MenuGuard00394260() { void *menu=GetSystemMenu((HWND)(*(void**)&ApplicationHWnd),FALSE); EnableMenuItem(menu,SC_CLOSE,MF_GRAYED); }
 ~MenuGuard00394260() { void *menu=GetSystemMenu((HWND)(*(void**)&ApplicationHWnd),FALSE); EnableMenuItem(menu,SC_CLOSE,MF_ENABLED); }
};
struct Stream00394260 { char bytes[0x10]; Stream00394260() {D0004B344(this);} ~Stream00394260() {D0000512D(this);} };
struct Context00394260 { char bytes[0x10]; Context00394260(int a,int b) {D00049800(this,a,b);} ~Context00394260() {D0001372D(this);} };
class StatsCollector { public: StatsCollector(); void reset(); char m_bytes[0x68]; };
static __forceinline void pump00394260() { V014(Rva0134FAA0); Rva0090F050(); }
static __forceinline void progress00394260(void *self,int n) { if((F<void*,0x118>(self))) V004i((F<void*,0x118>(self)),n); }
static __forceinline int colorCount00394260(void *p) { int &n=(F<int,0x3c>(p));if(!n)n=(F<int,0x34>(p));return n; }
static __declspec(noinline) void checkForDuplicateColors(GameInfo *game) {
 if(!game) return;
 for(int i=7;i>=0;--i) {
  void *slot=D0001EC18(game,i);
  if(!slot || !D00040593(slot)) continue;
  int color=(F<int,0xc>(slot));
  if(color<0 || color>=colorCount00394260((*(void**)&TheMultiplayerSettings))) continue;
  (F<int,0xc>(slot))=-1;
  if(!D00021BC5(game,color,-1)) (F<int,0xc>(slot))=color;
 }
}
typedef _STL::hash_map<int,void*,_STL::hash<int>,_STL::equal_to<int> > ObjectHash00394260;
struct TeamsInfoNode00394260 { short m_previous,m_next,m_chainNext,m_chainPrevious; int m_entry,m_extra; };
struct TeamsInfoRec00394260 { char m_tree[0xc]; _STL::vector<TeamsInfoNode00394260> m_nodes; TeamsInfoNode00394260 *getNode(int index) { return &m_nodes[index]; } };
#define teamInfo00394260() ((TeamsInfoRec00394260*)((char*)(*(void**)&TheSidesList)+0x630))
static __forceinline void setObserverPlayer00394260(void *bar,void *player) { (F<void*,0x274>(bar))=player; }
class Player00394260 { public: int getPlayerIndex() const { return m_playerIndex; } int get258() const { return m_258; } char m_pad[0x24]; int m_playerIndex; char m_pad28[0x258-0x28]; int m_258; };
struct Waypoint00394260 { char m_pad[0xc]; Coord00394260 m_location; const Coord00394260 *getLocation() const { return &m_location; } };
struct GameSlot00394260 { char m_pad[0x10]; int m_startPos; int getStartPos() const { return m_startPos; } };
class Recorder00394260 { public: int getMode() const { return m_mode; } int getPlayerIndex2a4() const { return m_2a4; } char m_pad[0x2a4]; int m_2a4; int m_2a8; int m_mode; };
struct KindTemplate00394260 { char m_pad[0xc8]; _STL::bitset<128> m_kindOf; bool isKindOf(int k) const { return m_kindOf.test(k); } };
class GameSlot; class GameInfo { public: GameSlot *getSlot(int slotNum); };
#define getSlot00394260(g,i) ((void*)((GameInfo*)(g))->getSlot(i))
class PlayerList00394260 { public: void *getLocalPlayer() { return m_local; } void *getNeutralPlayer() { return m_neutral; } char m_pad[0xc]; void *m_local; void *m_10; void *m_neutral; };
#define localPlayer00394260() (((PlayerList00394260*)(*(void**)&ThePlayerList))->getLocalPlayer())
struct HashNode00394260 { HashNode00394260 *next; unsigned id; void *object; };
template<int Offset> static __forceinline void ensureTree00394260(void *self,unsigned id,const char *name) {
 ObjectHash00394260 &hash=(F<ObjectHash00394260,0xb0>(self));
 ObjectHash00394260::iterator it=hash.find(id);
 (F<void*,Offset>(self))=(it==hash.end())?0:(*it).second;
 if(!(F<void*,Offset>(self))) {
  void *type=D00028560((*(void**)&TheThingFactory),AsciiString(name));
  if(type) {
   if(!(F<bool,0x11fc>((*(void**)&TheWritableGlobalData)))) {
    union { bool b; int pad; } flag; flag.b=false; AssetList00394260 assets;
    D00017A12(type,&assets,&flag.b); Rva009EBAC0((int)&assets);
   }
   void *team=(F<void*,0x230>(F<void*,0x14>((*(void**)&ThePlayerList))));
   (F<void*,Offset>(self))=D0004494A((*(void**)&TheThingFactory),type,team,Flags00394260(),id);
   if((F<void*,Offset>(self))) D00005A7E(V028p((F<void*,Offset>(self))),id);
  }
 }
}
inline int templateCount00394260() { return ((F<char*,0xc>((*(void**)&ThePlayerTemplateStore)))-(F<char*,8>((*(void**)&ThePlayerTemplateStore))))/0x124; }
// Native wide return: one pointer, nontrivial cleanup, hidden result pointer.
extern "C" void __identifier("?releaseBuffer@?$StringBase@G@@AAEXXZ")() throw(...);
#define b_008881d0 __identifier("?releaseBuffer@?$StringBase@G@@AAEXXZ")
struct Wide00394260 {
 void *p;
 ~Wide00394260() { union { void(*entry)();void(Receiver00394260::*member)(); } c; c.entry=b_008881d0; (((Receiver00394260*)this)->*c.member)(); }
 const unsigned short *str() const { return p?(const unsigned short*)((char*)p+8):(const unsigned short*)L""; }
};
extern "C" void __identifier("?getGameName@GameSpyStagingRoom@@QBE?AVUnicodeString@@XZ")() throw(...); extern "C" void __identifier("?WideCharStringToMultiByte@@YA?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@PBG@Z")() throw(...);
typedef Wide00394260(Receiver00394260::*WideMember00394260)();
static __forceinline WideMember00394260 wideMember00394260() {
 union {void(*entry)();WideMember00394260 member;}c;c.entry=__identifier("?getGameName@GameSpyStagingRoom@@QBE?AVUnicodeString@@XZ");return c.member;
}
#define D0002C7B4(self) ((((Receiver00394260*)(self))->*wideMember00394260())())
#define D00025C98(s) (((_STL::string(__cdecl*)(const unsigned short*))__identifier("?WideCharStringToMultiByte@@YA?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@PBG@Z"))(s))
// Witnessed 12-byte reference node, same vtable/layout as Bfme5NodeMakers.cpp.
extern "C" void *__identifier("??_7Rva00385E50VptrZeroObject@@6B@");
#define g_bfme5RefVtable __identifier("??_7Rva00385E50VptrZeroObject@@6B@")
struct Bfme5RefNode { void *m_bfmeVptr; int m_bfmeRefCount; int m_bfmePad; };
class TimedOperation00394260 { public: virtual void release(int deletingFlag); int m_refCount; };
class LoadGameFadeHolder {
public:
 Bfme5RefNode *p;
 __forceinline LoadGameFadeHolder() throw() {
  Bfme5RefNode *q=(Bfme5RefNode*)operator new(12);
  Bfme5RefNode *r;
  if(q) { q->m_bfmeRefCount=0; q->m_bfmeVptr=&g_bfme5RefVtable; r=q; } else r=0;
  p=r;
  if(p) ++p->m_bfmeRefCount;
 }
 LoadGameFadeHolder(const LoadGameFadeHolder &other) : p(other.p) { if(p) ++p->m_bfmeRefCount; }
 ~LoadGameFadeHolder() { TimedOperation00394260 *current=(TimedOperation00394260*)p; if(current) { if(--current->m_refCount<=0) current->release(1); } }
};
extern bool postTimedOp(LoadGameFadeHolder,void*);
// Complete retail control-flow draft. Raw views keep unproved field identities opaque.
static __forceinline const KindOfType *kindRef(const KindOfType &k) { return &k; }
void GameLogic::startNewGame(Bool loadingSaveGame)
{
    int i;
    Rva009EBBE0(0);
    {
        Preferences00394260 prefs;
        if ((F<bool,0x1278>((*(void**)&TheWritableGlobalData)))) {
            const AsciiString key("IsThreadedLoad");
            AsciiString *value=D0003E6DA(prefs.data+4,key);
            value->StringBase<char>::set("no",2);
        } else {
            const AsciiString key("IsThreadedLoad");
            AsciiString *value=D0003E6DA(prefs.data+4,key);
            value->StringBase<char>::set("yes",3);
        }
        D00030495(&prefs);
    }
    MenuGuard00394260 menuGuard;
    V178((*(void**)&TheAudio));
    (F<bool,0x94>(this))=true;
    if((*(void**)&Watchdog0040F780)) D0003F7B5((*(void**)&Watchdog0040F780));
    V014((*(void**)&TheWindowManager));
    (F<bool,0x114>(this))=(F<bool,0xe60>((*(void**)&TheWritableGlobalData)));
    Rva009EBC00(2);
    (F<bool,0x95>(this))=loadingSaveGame;
    if((F<int,0x10c>(this))==6 || (F<int,0x10c>(this))==0 || (F<int,0x10c>(this))==7)
        (F<bool,0x1e>((*(void**)&TheWritableGlobalData)))=true;
    g_Va012EF1DC=true;
    (F<bool,0x69>(this))=true;
    D0003D578((*(void**)&TheMouse),false);
    if((F<bool,0x6d>(this))) D0002518A((*(void**)&TheTransitionHandler));
    if(!loadingSaveGame) {
        D0002A0DB((*(void**)&TheGameState),(F<AsciiString,8>((*(void**)&TheWritableGlobalData))));
        D00023F9C((*(void**)&TheGameState),(F<AsciiString,8>((*(void**)&TheWritableGlobalData))));
        if(!(F<bool,0xa0>(this))) {
            if((F<int,0x10c>(this))==0 || (F<int,0x10c>(this))==7) {
                if((F<void*,0xa4>(this))) {
                    V020((F<void*,0xa4>(this)));
                    if((F<void*,0xa4>(this))) V004i((F<void*,0xa4>(this)),1);
                    (F<void*,0xa4>(this))=0;
                }
            }
            (F<bool,0xa0>(this))=true;
        }
    }
    if(!(F<bool,0x6d>(this))) V010((*(void**)&TheTransitionHandler));
    pump00394260();
    (F<int,0x110>(this))=1000;
    D00024893(this,loadingSaveGame);
    (F<bool,0xbb9>((*(void**)&TheWritableGlobalData)))=true;
    (F<bool,0x91>(this))=true; (F<bool,0x92>(this))=true; (F<bool,0x93>(this))=true;
    (F<int,0x98>(this))=-1;
    GameInfo *game=0;
    (*(void**)&TheGameInfo)=0;
    pump00394260();
    if((*(void**)&TheNetwork)) {
        pump00394260();
        if((*(void**)&TheLAN)) (*(void**)&TheGameInfo)=game=(GameInfo*)V0C0p((*(void**)&TheLAN));
        else (*(void**)&TheGameInfo)=game=(GameInfo*)(*(void**)&TheGameSpyGame);
        pump00394260();
    } else {
        pump00394260();
        if((*(void**)&TheRecorder) && D00043EEB((*(void**)&TheRecorder))==1)
            (*(void**)&TheGameInfo)=game=(GameInfo*)((char*)(*(void**)&TheRecorder)+0x20);
        else if((F<int,0x10c>(this))==2) (*(void**)&TheGameInfo)=game=(GameInfo*)(*(void**)&TheSkirmishGameInfo);
        else if((F<int,0x10c>(this))==6) (*(void**)&TheGameInfo)=game=(GameInfo*)g_Va012F7090;
        pump00394260();
    }
    pump00394260();
    checkForDuplicateColors(game);
    pump00394260();
    Encoded00394260 skirmish(false);
    if(game) {
        for(i=0;i<8;++i) {
            pump00394260();
            void *slot=getSlot00394260(game,i);
            if(!loadingSaveGame) D000324CA(slot);
            if(D000422DF(slot)) skirmish.value=0x637ab774;
        }
    } else if((F<int,0x10c>(this))==0 || (F<int,0x10c>(this))==7) {
        if((*(void**)&TheSkirmishGameInfo)) { V000i((char*)(*(void**)&TheSkirmishGameInfo)+0x58,1); (*(void**)&TheSkirmishGameInfo)=0; }
    }
    pump00394260();
    populateRandomStartPosition(game);
    randomSide00394260(game);
    if(!(F<void*,0x118>(this))) {
        (F<void*,0x118>(this))=D00018D3B(this,loadingSaveGame);
        if((F<void*,0x118>(this))) V008p((F<void*,0x118>(this)),game);
    }
    progress00394260(this,0);
    pump00394260();
    if((F<void*,0xa4>(this))) {
        V020((F<void*,0xa4>(this)));
        if((F<void*,0xa4>(this))) V004i((F<void*,0xa4>(this)),1);
        (F<void*,0xa4>(this))=0;
    }
    setFPMode();
    (F<bool,0xa0>(this))=false;
    progress00394260(this,1);
    (F<int,0x3c>(this))=0;
    pump00394260();
    D00034644(this,(F<AsciiString,8>((*(void**)&TheWritableGlobalData))));
    pump00394260();
    D00022697((*(void**)&TheLuaScriptEngine),&(F<AsciiString,8>((*(void**)&TheWritableGlobalData))));
    { AssetList00394260 assets; Rva009EBA80((int)&assets); }
    {
        Stream00394260 stream;
        if(D0004AAB1(&stream,(F<AsciiString,8>((*(void**)&TheWritableGlobalData))))) {
            Context00394260 context(1,2);
            V010map((*(void**)&TheTerrainLogic),(F<AsciiString,8>((*(void**)&TheWritableGlobalData))),&stream,false,!loadingSaveGame);
        }
    }
    D00003D5F((*(void**)&TheSidesList));
    D000015F0(this,(F<AsciiString,8>((*(void**)&TheWritableGlobalData))));
    progress00394260(this,2);
    pump00394260(); pump00394260();
    if(game) {
        int index=teamInfo00394260()->getNode(0)->m_previous;
        while(index) {
            int next=teamInfo00394260()->getNode(index)->m_previous;
            if(teamInfo00394260()->getNode(index)->m_chainPrevious) D0000FDF8(teamInfo00394260(),index);
            index=next;
        }
        if(V03Cb((*(void**)&TheGameEngine)) || Rva00389840(skirmish.value,skirmish.value)) D00028155((*(void**)&TheSidesList));
        D000298E3(this,skirmish,3);
        V010((*(void**)&TheVictoryConditions));
    }
    D00046254(this);
    if((*(void**)&TheSidesList) && (F<bool,0x668>((*(void**)&TheSidesList)))) D00024B36((*(void**)&TheSidesList));
    progress00394260(this,12);
    V010((*(void**)&TheTeamFactory));
    pump00394260();
    V024((*(void**)&ThePlayerList));
    progress00394260(this,13);
    if(!(F<int,0x1a0>(this))) setFPMode();
    ++(F<int,0x1a0>(this));
    V024((*(void**)&TheScriptEngine));
    pump00394260();
    progress00394260(this,14);
    pump00394260();
    progress00394260(this,16);
    V018p((*(void**)&TheRadar),(*(void**)&TheTerrainLogic));
    (F<bool,0x12be>((*(void**)&TheInGameUI)))=false;
    V030((*(void**)&TheVictoryConditions));
    progress00394260(this,17);
    Region00394260 extent;
    V020p((*(void**)&TheTerrainLogic),&extent);
    (F<float,0x34>((*(void**)&TheGameLogic)))=extent.hi.x-extent.lo.x;
    (F<float,0x38>((*(void**)&TheGameLogic)))=extent.hi.y-extent.lo.y;
    initShroud00394260((*(void**)&TheShroudManager),&extent,0.0f);
    notifyShroud00394260((*(void**)&TheShroudManager));
    initPartition00394260((*(void**)&ThePartitionManager),&extent);
    if((*(void**)&TheTaintManager)) { initTaint00394260((*(void**)&TheTaintManager),&extent,0.0f); resetTaint00394260((*(void**)&TheTaintManager)); }
    V158p((*(void**)&TheDisplay),&extent);
    V014i((*(void**)&TheGhostObjectManager),((Player00394260*)localPlayer00394260())->getPlayerIndex());
    V010((*(void**)&TheGhostObjectManager));
    pump00394260(); progress00394260(this,18); pump00394260();
    V014b((*(void**)&TheTerrainLogic),loadingSaveGame);
    pump00394260(); progress00394260(this,19);
    D00035C56((*(void**)&TheLargeGroupAudio));
    progress00394260(this,20);
    D0004AE4E((F<void*,0xc>((*(void**)&TheAI))));
    pump00394260();
    D0002835D(this,loadingSaveGame);
    pump00394260(); progress00394260(this,30);
    V010p((*(void**)&TheRadar),(*(void**)&TheTerrainLogic));
    void *observer=D0002F586((*(void**)&ThePlayerList),D0003ADD7((*(void**)&TheBfmeGenAE),"ReplayObserver"));
    revealPermanently00394260((*(void**)&TheShroudManager),(F<int,0x24>(observer)));
    if(game) {
        for(i=0;i<8;++i) {
            void *slot=getSlot00394260(game,i);
            pump00394260();
            if(!slot || !D00040593(slot)) continue;
            void *player=D0002F586((*(void**)&ThePlayerList),D0003ADD7((*(void**)&TheBfmeGenAE),str00394260((F<AsciiString,0x2c>(slot)))));
            if(!player) continue;
            if((F<int,0x14>(slot))==-2) revealPermanently00394260((*(void**)&TheShroudManager),(F<int,0x24>(player)));
            else if(!(F<bool,0x18>((*(void**)&TheMultiplayerSettings)))) reveal00394260((*(void**)&TheShroudManager),(F<int,0x24>(player)));
        }
    }
    pump00394260();
    ObjectMapVector created;
    pump00394260();
    if(loadingSaveGame) {
        for(void *mapObject=(F<void*,0>((*(void**)&BfmeTheMapObjectListHolder)));mapObject;mapObject=(F<void*,4>(mapObject))) {
            void *type=D00012814(mapObject);
            if(!type) continue;
            if(!((KindTemplate00394260*)type)->isKindOf(93) && !((KindTemplate00394260*)type)->isKindOf(94)) continue;
            Coord00394260 pos=*D0001325A(mapObject);
            Matrix00394260 matrix;
            if(((KindTemplate00394260*)type)->isKindOf(93)) D000364AD((*(void**)&TheTerrainLogic),type,&pos,&matrix,1.0f);
            else if(((KindTemplate00394260*)type)->isKindOf(94)) D000050C9((*(void**)&TheTerrainLogic),type,&pos,&matrix,1.0f);
        }
        rva0038F7B0(&created,kindRef((KindOfType)59),0,true);
    } else {
        rva0038F7B0(&created,kindRef((KindOfType)59),0,false);
        ensureTree00394260<0x14c>(this,99999999,"TheOneTree");
        ensureTree00394260<0x150>(this,99999998,"TheNonInteractableTree");
        ensureTree00394260<0x154>(this,99999996,"TheGrabbableTree");
        ensureTree00394260<0x158>(this,99999997,"TheHarvestableTree");
        for(ObjectMapVector00394260::iterator i=created.begin();i!=created.end();++i) {
            pump00394260(); D000017A8(i->first,(char*)i->second+0x24);
        }
    }
    progress00394260(this,40);
    int count=41;
    if(game && !loadingSaveGame) {
        for(i=0;i<8;++i) {
            void *slot=getSlot00394260(game,i);
            pump00394260();
            if(!slot || !D00040593(slot)) continue;
            void *player=D0002F586((*(void**)&ThePlayerList),D0003ADD7((*(void**)&TheBfmeGenAE),str00394260((F<AsciiString,0x2c>(slot)))));
            if(player) {
                if((F<int,0x14>(slot))==-2) {
                    (F<int,0x14>(slot))=0;
                    void *pt=D0002CD8B((*(void**)&ThePlayerTemplateStore),D0003ADD7((*(void**)&TheBfmeGenAE),"FactionObserver"));
                    if(pt) for(int j=0;j<templateCount00394260();++j) {
                        pump00394260();
                        if(pt==D00037BD2((*(void**)&ThePlayerTemplateStore),j)) {
                            (F<int,0x14>(slot))=j;
                            if(j<=-2) (F<int,0x10>(slot))=-1;
                            break;
                        }
                    }
                } else {
                    void *pt=D00037BD2((*(void**)&ThePlayerTemplateStore),(F<int,0x14>(slot)));
                    placeNetwork00394260(i,slot,player,pt);
                }
            }
            progress00394260(this,count++);
        }
    }
    pump00394260(); progress00394260(this,50);
    V038((*(void**)&TheParticleSystemManager)); Sleep(1);
    D00002914((*(void**)&TheControlBar)); D00038497((*(void**)&TheControlBar),false);
    preloadSpellTextures0059A3D0(); V018((*(void**)&TheTerrainVisual)); Sleep(1);
    progress00394260(this,95); Sleep(1);
    V110(TheTacticalView); Sleep(1); V138(TheTacticalView); Sleep(1);
    if((*(void**)&TheRecorder)) D00002A22((*(void**)&TheRecorder));
    AsciiString cameraName=D0003EC7A((*(void**)&TheBfmeGenAE),D00009304(&(*(int*)&TheKey_InitialCameraPosition)));
    pump00394260();
    if(game) {
        void *slot;
        { int localSlot; bfmePopulateGameReport(game,&localSlot); slot=getSlot00394260(game,localSlot); }
        if(D000279CB(slot)) cameraName.format(AsciiString("Player_%d_Start"),((GameSlot00394260*)slot)->getStartPos()+1);
    }
    pump00394260(); progress00394260(this,96);
    V058(TheTacticalView); V110(TheTacticalView); V138(TheTacticalView);
    void *way=Rva00388820_FindWaypointByName(cameraName);
    if(way) { const Coord00394260 *loc=((Waypoint00394260*)way)->getLocation(); Coord00394260 pos; pos.x=loc->x; pos.y=loc->y; pos.z=loc->z; V0C4look(TheTacticalView,&pos,0,0,false); }
    else { Coord00394260 pos={50,50,0}; V0C4look(TheTacticalView,&pos,0,0,false); }
    progress00394260(this,97);
    V014((*(void**)&ThePartitionManager)); pump00394260();
    if(!loadingSaveGame) V028((*(void**)&ThePlayerList));
    V024((*(void**)&TheVictorySystem));
    if(!loadingSaveGame && ((F<int,0x10c>(this))==0 || (F<int,0x10c>(this))==7 ||
        ((*(void**)&TheRecorder) && D00043EEB((*(void**)&TheRecorder))==1 && (((Recorder00394260*)(*(void**)&TheRecorder))->getMode()==0 || ((Recorder00394260*)(*(void**)&TheRecorder))->getMode()==7)))) {
        pump00394260();
        for(i=0;i<32;++i) {
            void *player=D00044F30((*(void**)&ThePlayerList),i);
            if(player && !(F<int,0x2c>(player))) {
                D000380FA(player,(float)(F<int,0x8c>(this)),false);
                D000259CD(player,((Player00394260*)player)->get258());
            }
        }
    }
    if((F<int,0x10c>(this))==1 || (F<int,0x10c>(this))==5 || (F<int,0x10c>(this))==2 ||
        ((*(void**)&TheRecorder) && D00043EEB((*(void**)&TheRecorder))==1 && (((Recorder00394260*)(*(void**)&TheRecorder))->getMode()==2 || ((Recorder00394260*)(*(void**)&TheRecorder))->getMode()==1 || ((Recorder00394260*)(*(void**)&TheRecorder))->getMode()==5)))
        (F<int,0x110>(this))=(F<int,0xec0>((*(void**)&TheWritableGlobalData)));
    if(((F<int,0x10c>(this))==1 || (F<int,0x10c>(this))==5) && (*(void**)&TheNetwork)) { V074((*(void**)&TheNetwork)); V024i((*(void**)&TheNetwork),0); }
    if(!(F<bool,0x11fc>((*(void**)&TheWritableGlobalData)))) {
        union { bool b; int pad; } flag; flag.b=false; AssetList00394260 assets;
        D0004AABB((*(void**)&TheScriptEngine),&assets,&flag.b); Rva009EBAC0((int)&assets);
    }
    while((unsigned)bfmeForward_009EBB60()<100) { pump00394260(); D00008DEB(this); Sleep(100); }
    if((F<int,0x10c>(this))==4) {
        if(!(F<int,0x48>((*(void**)&TheShell)))) { D000339A6((*(void**)&TheShell),AsciiString("MainMenu.apt"),false); HideControlBar(true); }
        else {
            if(D0004A336((*(void**)&TheShell))) { V010i(D0004A336((*(void**)&TheShell)),0); V014(D0004A336((*(void**)&TheShell))); }
            HideControlBar(true);
        }
    } else {
        if(TheStatsCollector) TheStatsCollector->reset();
        else if((F<int,0xccc>((*(void**)&TheWritableGlobalData)))>0) { TheStatsCollector=new StatsCollector; TheStatsCollector->reset(); }
        if((F<int,0x10c>(this))==3) {
            D000466E1((*(void**)&ThePlayerList),D0002F586((*(void**)&ThePlayerList),D0003ADD7((*(void**)&TheBfmeGenAE),"ReplayObserver")));
            setObserverPlayer00394260((*(void**)&TheControlBar),D00044F30((*(void**)&ThePlayerList),((Recorder00394260*)(*(void**)&TheRecorder))->getPlayerIndex2a4()));
            (F<bool,0xd>((*(void**)&TheRadar)))=true;
            notifyShroud00394260((*(void**)&TheShroudManager));
            if((*(void**)&TheTaintManager)) resetTaint00394260((*(void**)&TheTaintManager));
            D00019B64((*(void**)&TheControlBar),localPlayer00394260());
        } else {
            void *player=localPlayer00394260();
            D000466E1((*(void**)&ThePlayerList),((PlayerList00394260*)(*(void**)&ThePlayerList))->getNeutralPlayer());
            D000466E1((*(void**)&ThePlayerList),player);
            D00019B64((*(void**)&TheControlBar),localPlayer00394260());
            setObserverPlayer00394260((*(void**)&TheControlBar),0);
        }
    }
    V140b(TheTacticalView,true); pump00394260();
    if(g_aiTargetDispatchSuppressed) D00014B14(&g_aiTargetDispatchSuppressed);
    if(D0004A7A5((*(void**)&TheRecorder))) {
        for(i=0;i<32;++i) {
            void *player=D00044F30((*(void**)&ThePlayerList),i);
            pump00394260();
            if(player && D000179BD(player)) D0002F1CB(player,callback0038AE10,0);
        }
    }
    D00031C05((*(void**)&TheControlBar),localPlayer00394260());
    if(!loadingSaveGame) D00032B14((*(void**)&TheAptPalantir));
    if((F<int,0x10c>(this))==4) HideControlBar(true); else ShowControlBar(false);
    if(!(F<bool,0x6d>(this)) && !(F<bool,0x74>(this)) && !(F<int,0x1b8>((*(void**)&g_rva012F19E8WindowManager)))) {
        D00045C28((*(void**)&TheTransitionHandler),AsciiString("FadeWholeScreen"),false); D0002518A((*(void**)&TheTransitionHandler));
    }
    (F<bool,0xbb9>((*(void**)&TheWritableGlobalData)))=false;
    if((*(void**)&TheGameSpyBuddyMessageQueue) && (*(void**)&TheGameSpyGame) && (F<int,0x10c>(this))==5) {
        Message00394260 message;
        message.buddyRequestType=BuddyRequest::BUDDYREQUEST_SETSTATUS; message.arg.status.status=GP_PLAYING; strcpy(message.arg.status.statusString,"Playing");
        sprintf(message.arg.status.locationString,"%s",D00025C98(D0002C7B4((*(void**)&TheGameSpyGame)).str()).c_str());
        V018p((*(void**)&TheGameSpyBuddyMessageQueue),&message);
    }
    if(!loadingSaveGame) {
        for(void *draw=V07Cp((*(void**)&TheGameClient));draw;draw=(F<void*,0x104>(draw))) { pump00394260(); D000323E9(draw); }
    }
    (F<bool,0x69>(this))=false; Sleep(0); if((*(void**)&TheGameEngine)) V040((*(void**)&TheGameEngine));
    if(TheTacticalView && V1C8b(TheTacticalView)) {
        V1CC(TheTacticalView,0,0,0,true); Sleep(0); if((*(void**)&TheGameEngine)) V040((*(void**)&TheGameEngine));
    }
    if((F<void*,0x118>(this))) {
        Sleep(0); if((*(void**)&TheGameEngine)) V040((*(void**)&TheGameEngine));
        while((unsigned)bfmeForward_009EBB40()<100) { pump00394260(); Sleep(1); }
    } else { while((unsigned)bfmeForward_009EBB40()<100) { pump00394260(); Sleep(1); } }
    (F<bool,0x6d>(this))=false; g_Va012EF1DC=false; (F<bool,0x40>(this))=true;
    if(D00041FF1((*(void**)&TheLivingWorldManager)) && !loadingSaveGame) D00002E64((char*)this+0x170);
    V010(CommandsAt012ED5F4); D0000324C(this); (F<bool,0x6c>(this))=false; D00003486(this);
    --(F<int,0x1a0>(this));
    if(V0F0b((*(void**)&TheDisplay)) && (F<void*,0x118>(this)))
        while(!V014bret((F<void*,0x118>(this)))) Sleep(5);
    int mode=(F<int,0x10c>(this));
    if(mode==2 || mode==6 || mode==1 || mode==5) {
        postTimedOp(LoadGameFadeHolder(),&fadeQueueKey);
        if((F<void*,0x118>(this))) (F<bool,0xc>(F<void*,0x118>(this)))=false;
        if((F<int,0x10c>(this))==6) { g_Va012F089C=98.0f; (F<bool,0x111>((*(void**)&TheDisplay)))=true; } else g_Va012F089C=98.0f;
        V0D8((*(void**)&TheAudio),0,true);
    }
    if(g_deepCRC) (F<int,0xcb4>((*(void**)&TheWritableGlobalData)))=2;
    else if(g_liteCRC) (F<int,0xcb4>((*(void**)&TheWritableGlobalData)))=5;
    BfmeSavedClientFrame=0; Rva009EBC00(0);
    if((*(void**)&Watchdog0040F780)) D00030071((*(void**)&Watchdog0040F780));
}

// Globals this unit owns, read from the retail image.
// retail 0x012F7090: game info pointer in zero-initialised data
extern "C" unsigned int __identifier("?g_Va012F7090@@3PAXA") = 0;
