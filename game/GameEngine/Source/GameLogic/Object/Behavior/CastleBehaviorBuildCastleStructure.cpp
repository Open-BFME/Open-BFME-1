// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/GameEngine/Source/GameLogic/Object
// stlport
//
// Retail 0x00371650, 950 bytes: builds one structure of a castle's build list.
// Its caller 0x00374F20 passes a local BuildListInfo and a bool through the
// CastleBehavior receiver and registers the returned Object. The name is the one
// of its BFME 2 twin, the matched CastleBehavior::buildCastleStructure; retail's
// thunk order confirms it here with the BuildListInfo taken by reference
// (tools/ilt_oracle.py: exact).
//
// BFME 1 differs from that twin in layout (KindOf words at template +0xC8, flag
// at +0xAC, module filter at +0x3C, fade time at +0x28) and has neither the
// damage transfer nor the placement query.

#include "ascii_string.h"
#include <math.h>

#define _STLP_NO_EXCEPTIONS 1
#include <bitset>
#define _OPERATOR_NEW_DEFINED_
#include "matrix3d.h"

typedef bool Bool;
typedef int Int;
typedef unsigned int UnsignedInt;
typedef unsigned short UnsignedInt16;
typedef float Real;


#include "../../../../../Libraries/Include/Lib/Coord3D.h"

// WWLib's StringBase buffer header: an AsciiString holds one pointer to it.
struct AsciiStringBuffer
{
	Int refCount;
	UnsignedInt16 length;
	UnsignedInt16 capacity;
};

static inline bool isStringEmpty(const AsciiString &s)
{
	const AsciiStringBuffer *buffer = *(const AsciiStringBuffer *const *)&s;
	return buffer == 0 || buffer->length == 0;
}

class Player;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/PlayerList.h
class PlayerList
{
public:
	char m_pad00[0x14];
	Player *m_players[32];						// +0x14, [0] is the neutral player
};

extern PlayerList *ThePlayerList;

class GameLogic
{
public:
	Int getFrame() const { return m_frame; }
	char m_pad00[0x3c];
	Int m_frame;
};

extern GameLogic *TheGameLogic;

class GlobalData
{
public:
	char m_pad00[0xa88];
	Int m_debugAI;
};

extern GlobalData *TheWritableGlobalData;

// The 0x0039F0A0 filter body reached through ILT 0x0001B437.
class Rva0039F0A0
{
public:
	Bool accepts(const void *thing, Player *a, Player *b);
};

// Body 0x001BE220 reached through ILT 0x0002852E: signed condition word and
// unsigned duration on the created object.
class Rva001BE220Receiver
{
public:
	void dispatch(Int condition, UnsignedInt duration);
};

// Drawable body 0x00410D80 reached through ILT 0x00046A1F.
class BfmeA1057
{
public:
	void bfmeGo1057A(Int frames);
};

class Drawable
{
	friend class CastleBehavior;
private:
	void applyPendingModelConditionFlags(Bool apply);
};

enum KindOfType
{
	KINDOF_59 = 59,
	KINDOF_99 = 99
};

// Native BitFlags over the STLport bitset, as the upstream
// GameEngine/Include/Common/BitFlags.h spells it.
template <int NUMBITS>
class BitFlags
{
public:
	inline Bool test(Int i) const { return m_bits.test(i); }

private:
	_STL::bitset<NUMBITS> m_bits;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class Overridable
{
public:
	void *m_vtable;
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	__forceinline Bool isKindOf(KindOfType t) const { return m_kindOf.test(t); }

private:
	char m_pad08[0xc8 - 0x08];
	BitFlags<218> m_kindOf;
};

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingFactory.h
class ThingFactory;

extern ThingFactory *TheThingFactory;

class BuildListInfo
{
public:
	AsciiString getTemplateName() const;
	// Written through the offset: the body stores the new object's id at +0x48
	// (m_objectID, as in AIPlayerOnStructureProduced.cpp) and a frame at +0x4C,
	// the order of Zero Hour's m_objectID and m_objectTimestamp, while the
	// layout witness names +0x4C m_objectID.
	void setObjectTimestamp_LocalView(UnsignedInt frame)
	{
		*(UnsignedInt *)((char *)this + 0x4c) = frame;
	}


	void *m_vtable;
	char m_pad04[0x0c - 0x04];
	Coord3D m_location;
	Real m_rallyOffsetX;
	Real m_rallyOffsetY;
	Real m_angle;
	char m_pad24[0x48 - 0x24];
	Int m_objectID;							// +0x48
};

class ExitInterface
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07(const Coord3D *pos);
	virtual void slot08();
	virtual Bool slot09(Coord3D *pos, Bool a);
};

class ExitInterfaceSub;
class ExitInterfaceResult
{
public:
	virtual void slot00();
	virtual void slot00b();
};
class ExitInterfaceSub
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void *slot03();
};

class ExitInterfaceEntry
{
public:
	char m_pad00[0x0c];
	ExitInterfaceSub m_sub;
};

#define THING_TU_MEMBERS \
	const Matrix3D *getTransformMatrix() const { return &m_transform; } \
	const Real &getOrientation() const { return m_cachedAngle; }
#define OBJECT_TU_MEMBERS \
	Player *getControllingPlayer() const; \
	Int getID() const { return m_id; } \
	ExitInterface *getObjectExitInterface() const; \
	void setStatusBit(Int bit, Bool set);
#include "object.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ScriptEngine.h
class ScriptEngine
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	// vtable slot 29 (+0x74) -> ILT 0x00031F25 -> body 0x00349730.
	virtual void rva00349730(Object *obj, const AsciiString &name);

	void AppendDebugMessage(const AsciiString &strToAdd, Bool mustAdd);
};

extern ScriptEngine *TheScriptEngine;

class CastleBehaviorModuleData
{
public:
	char m_pad00[0x28];
	Real m_fadeInTime;
	char m_pad2c[0x3c - 0x2c];
	Rva0039F0A0 m_filter;
};

class CastleFactoryView
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual Object *create(Object *owner, const void *definition, const Coord3D *position,
		Real angle, Player *player, Bool instant);
};

class CastleBehavior
{
public:
	Object *buildCastleStructure(BuildListInfo &record, Bool instant);

	Object *getOwner() const { return m_object; }
	void *getData() const { return m_moduleData; }

private:
	void *m_vtable;
	void *m_moduleData;
	Object *m_object;
	char m_pad0c[0x20 - 0x0c];
	CastleFactoryView m_ownedObjectFactory;
	char m_pad24[0xac - 0x24];
	Bool m_flagAC;
};

Real normalizeAngle(Real angle);
static inline void setCoord3D(Coord3D &out, Real x, Real y, Real z)
{
	out.x = x;
	out.y = y;
	out.z = z;
}

Object *CastleBehavior::buildCastleStructure(BuildListInfo &record, Bool instant)
{
	CastleBehaviorModuleData *data = (CastleBehaviorModuleData *)getData();
	Object *created = 0;
	AsciiString name = record.getTemplateName();
	if (isStringEmpty(name))
		return created;
	const ThingTemplate *type = reinterpret_cast<BfmeThingFactory *>(TheThingFactory)->findTemplate(name);
	if (!type)
		return created;
	if (type->isKindOf(KINDOF_99))
		return created;
	if (type->isKindOf(KINDOF_59))
		m_flagAC = true;
	Player *player = getOwner()->getControllingPlayer();
	if (!data->m_filter.accepts(type, 0, 0))
		player = ThePlayerList->m_players[0];
	if (!player)
		return created;
	Vector3 point(record.m_location.x, record.m_location.y, record.m_location.z);
	Matrix3D::Transform_Vector(*getOwner()->getTransformMatrix(), point, &point);
	Coord3D pos;
	setCoord3D(pos, point.X, point.Y, point.Z);
	const Real &ownerAngle = getOwner()->getOrientation();
	Real angle = record.m_angle;
	angle += ownerAngle;
	angle = normalizeAngle(angle);
	created = m_ownedObjectFactory.create(getOwner(), type, &pos, angle, player, instant);
	if (created)
	{
		record.m_objectID = created->getID();
		record.setObjectTimestamp_LocalView(TheGameLogic->getFrame() + 1);
		if (TheWritableGlobalData->m_debugAI)
		{
			AsciiString message;
			((StringBase<char> &)message).concat((const StringBase<char> &)name);
			((StringBase<char> &)message).concat(" - Building completed.");
			ScriptEngine *engine = TheScriptEngine;
			engine->AppendDebugMessage(name, false);
		}
		TheScriptEngine->rva00349730(created, AsciiString(""));
		if (!instant)
		{
			Int frames = (Int)(((CastleBehaviorModuleData *)getData())->m_fadeInTime * 30.0f);
			((BfmeA1057 *)created->getDrawable())->bfmeGo1057A(frames);
			((Rva001BE220Receiver *)created)->dispatch(0xcf, frames);
			created->setStatusBit(5, true);
			created->getDrawable()->applyPendingModelConditionFlags(false);
		}
		ExitInterface *exit = created->getObjectExitInterface();
		if (exit)
		{
			Bool hasOffset = false;
			if (fabs(record.m_rallyOffsetX) > 1.0f || fabs(record.m_rallyOffsetY) > 1.0f)
				hasOffset = true;
			Coord3D rally;
			if (!exit->slot09(&rally, true))
				rally = record.m_location;
			if (hasOffset)
			{
				rally.x += record.m_rallyOffsetX;
				rally.y += record.m_rallyOffsetY;
				exit->slot07(&rally);
			}
		}
		if (instant)
		{
			ExitInterfaceEntry **entry = (ExitInterfaceEntry **)created->m_behaviors;
			while (*entry)
			{
				ExitInterfaceResult *result = (ExitInterfaceResult *)(*entry)->m_sub.slot03();
				if (result)
					result->slot00b();
				++entry;
			}
		}
	}
	return created;
}
