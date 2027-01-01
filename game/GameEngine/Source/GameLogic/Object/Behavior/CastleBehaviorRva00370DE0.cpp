// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /GX- /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// ?rva00370DE0@CastleBehavior@@QAEXPAVObject@@@Z @ 0x00370DE0
//
// An object has entered the castle's trigger. Anything but an animal gets
// status bit 0x54 and its id noted. An animal that is scared is sent 150 units
// straight away from the object the castle keeps at +0xA0. The strings name the
// routine CastleBehavior::onTriggerEntered, but the incremental link table
// contradicts that spelling, so the member keeps its address.
//
// Donor: BFME 2's version of the routine (open-bfme-2, Rva00396E4ARemove.cpp).

#define _STLP_USE_NEWALLOC 1
#define _STLP_NO_EXCEPTIONS 1
#include <set>

#include "ascii_string.h"
#include "../../../../../Libraries/Source/math/MathCoord3D.h"

typedef int ObjectID;

class Overridable
{
public:
	// The body has to be in sight (0x00087A80): it tells the compiler that the
	// call leaves the log pointer alone, so one read of that serves.
	__declspec(noinline) const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

	void *m_vtable;
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	unsigned int getAnimalFlag() const { return m_flagsCC & 0x8000; }
	const AsciiString &getName() const { return m_name; }

private:
	unsigned char m_pad08[0x18];
	AsciiString m_name;
	unsigned char m_pad24[0xCC - 0x24];
	unsigned int m_flagsCC;
};

class Thing
{
public:
	const ThingTemplate *getTemplate() const
	{
		const ThingTemplate *thingTemplate = m_template;
		if (thingTemplate && thingTemplate->m_nextOverride)
			thingTemplate = (const ThingTemplate *)
				thingTemplate->m_nextOverride->getFinalOverride();
		return thingTemplate;
	}
	const Coord3DBase *getPosition() const { return &m_cachedPos; }

protected:
	void *m_vtable;
	ThingTemplate *m_template;
	unsigned char m_pad08[0x38 - 0x08];
	Coord3DBase m_cachedPos;
	unsigned char m_pad44[0x74 - 0x44];
	ObjectID m_id;
	unsigned char m_pad78[0x204 - 0x78];
};

class AIUpdateInterface;

class Object : public Thing
{
public:
	void setStatusBit(int bit, bool on);
	AIUpdateInterface *getAI() const { return m_ai; }
	ObjectID getID() const { return m_id; }

private:
	AIUpdateInterface *m_ai;
};

// What the AI's slot at +0x148 returns; its first slot answers "scared".
class Rva00370DE0Critter
{
public:
	virtual bool slot00();
};

class AIUpdateInterface
{
public:
	virtual void v00();	virtual void v01();	virtual void v02();	virtual void v03();
	virtual void v04();	virtual void v05();	virtual void v06();	virtual void v07();
	virtual void v08();	virtual void v09();	virtual void v10();	virtual void v11();
	virtual void v12();	virtual void v13();	virtual void v14();	virtual void v15();
	virtual void v16();	virtual void v17();	virtual void v18();	virtual void v19();
	virtual void v20();	virtual void v21();	virtual void v22();	virtual void v23();
	virtual void v24();	virtual void v25();	virtual void v26();	virtual void v27();
	virtual void v28();	virtual void v29();	virtual void v30();	virtual void v31();
	virtual void v32();	virtual void v33();	virtual void v34();	virtual void v35();
	virtual void v36();	virtual void v37();	virtual void v38();	virtual void v39();
	virtual void v40();	virtual void v41();	virtual void v42();	virtual void v43();
	virtual void v44();	virtual void v45();	virtual void v46();	virtual void v47();
	virtual void v48();	virtual void v49();	virtual void v50();	virtual void v51();
	virtual void v52();	virtual void v53();	virtual void v54();	virtual void v55();
	virtual void v56();	virtual void v57();	virtual void v58();	virtual void v59();
	virtual void v60();	virtual void v61();	virtual void v62();	virtual void v63();
	virtual void v64();	virtual void v65();	virtual void v66();	virtual void v67();
	virtual void v68();	virtual void v69();	virtual void v70();	virtual void v71();
	virtual void v72();	virtual void v73();	virtual void v74();	virtual void v75();
	virtual void v76();	virtual void v77();	virtual void v78();	virtual void v79();
	virtual void v80();	virtual void v81();
	virtual Rva00370DE0Critter *slot148();

	void requestPath(Coord3D *destination, bool isFinalGoal);
};

class Pathfinder
{
public:
	void removeGoal(Object *object);
};

class AI
{
public:
	unsigned char m_pad00[0x0C];
	Pathfinder *m_pathfinder;
};

class GameLogic
{
public:
	Object *findObjectByID(ObjectID id);
};

class CRCParameterCheck;
extern "C" void __cdecl bfmeRetailCritterDesyncLog(CRCParameterCheck *log, const char *format, ...);

extern CRCParameterCheck *TheCRCParameterCheck;
extern "C" bool __identifier("?g_Va012F0238@@3EA");
#define g_Va012F0238 __identifier("?g_Va012F0238@@3EA")
extern GameLogic *TheGameLogic;
extern AI *TheAI;

// The element name under which the ledger holds the set's insert.
struct Gen_t_000ef440_k4
{
	int value;
};

bool operator==(const Gen_t_000ef440_k4 &, const Gen_t_000ef440_k4 &);
bool operator<(const Gen_t_000ef440_k4 &, const Gen_t_000ef440_k4 &);

class CastleBehavior
{
public:
	void rva00370DE0(Object *object);

private:
	void noteOwnedObject(ObjectID id)
	{
		Gen_t_000ef440_k4 value;
		value.value = id;
		m_ownedObjectSetF4.insert(value);
	}

	unsigned char m_pad00[0xA0];
	ObjectID m_objectID;
	unsigned char m_padA4[0xF4 - 0xA4];
	_STL::set<Gen_t_000ef440_k4> m_ownedObjectSetF4;
};

static __forceinline void copyCoord(Coord3DBase &c, const Coord3DBase *pos)
{
	c.x = pos->x;
	c.y = pos->y;
	c.z = pos->z;
}

static __forceinline void scaleCoord(Coord3DBase &c, float factor)
{
	c.x *= factor;
	c.y *= factor;
	c.z *= factor;
}

void CastleBehavior::rva00370DE0(Object *object)
{
	if (object == 0)
		return;

	if (object->getTemplate()->getAnimalFlag())
	{
		Object *source = TheGameLogic->findObjectByID(m_objectID);
		if (source == 0)
			return;

		AIUpdateInterface *ai = object->getAI();
		if (ai == 0)
			return;

		Rva00370DE0Critter *critter = ai->slot148();
		if (critter == 0)
			return;

		if (g_Va012F0238 && TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"CritterDesync:  CastleBehavior::onTriggerEntered called with animal %s",
				object->getTemplate()->getName().str());

		if (!critter->slot00())
		{
			if (g_Va012F0238 && TheCRCParameterCheck)
				bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
					"CritterDesync:  animal %s not scared, returning.",
					object->getTemplate()->getName().str());
			return;
		}

		Coord3DBase position;
		copyCoord(position, object->getPosition());
		Coord3D &dest = (Coord3D &)position;
		dest.Sub(*source->getPosition());
		dest.Normalize();
		scaleCoord(position, 150.0f);
		dest.Add(*object->getPosition());

		TheAI->m_pathfinder->removeGoal(object);
		ai->requestPath(&dest, true);

		if (g_Va012F0238 && TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
				"CritterDesync:  animal %s is scared, requesting new path to pos %g,%g,%g.",
				object->getTemplate()->getName().str(), position.x, position.y, position.z);
		return;
	}

	object->setStatusBit(0x54, true);

	noteOwnedObject(object->getID());
}
