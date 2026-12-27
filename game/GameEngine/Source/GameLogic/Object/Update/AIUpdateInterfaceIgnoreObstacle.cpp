// ?ignoreObstacle@AIUpdateInterface@@QAEXPBVObject@@@Z
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// BFME AIUpdateInterface::ignoreObstacle, RVA 0x002739F0, 523 bytes: ZH store wrapped in CritterDesync logging.
// Thing::m_template is OVERRIDE<ThingTemplate>; its inlined operator* reads through &obj->m_template.
#include "ascii_string.h"

typedef int ObjectID;
static const ObjectID INVALID_ID = 0;

class Overridable
{
public:
	const Overridable *getFinalOverride() const
	{
		if (m_next)
			return m_next->getFinalOverride();
		return this;
	}
	char m_prefix[4];
	const Overridable *m_next;
};

class ThingTemplate : public Overridable
{
public:
	char m_pad08[0x20 - 8];
	AsciiString m_name;
};

template <class T> class OVERRIDE
{
public:
	const T *operator*() const
	{
		if (!m_overridable)
			return 0;
		return (T *)m_overridable->getFinalOverride();
	}
	operator const T *() const { return operator*(); }
private:
	const T *m_overridable;
};

class Object;
static inline const ThingTemplate *getTemplate(const Object *object);

class Object
{
public:
	friend const ThingTemplate *getTemplate(const Object *object);
	const ObjectID getID() const { return m_id; }

	char m_prefix[4];
	OVERRIDE<ThingTemplate> m_template;
	char m_pad08[0x74 - 8];
	ObjectID m_id;
};

static inline const ThingTemplate *getTemplate(const Object *object)
{ return object->m_template; }

typedef void (__cdecl *CritterLog)(void *, const char *, ...);
// Retail 0x012F0239 is ?Glo012F0239@@3_NA (data_rows.csv,
// S3CritterDesyncCountdown.cpp); g_012F0239 was only a pin nothing defines.
extern bool Glo012F0239;
#define g_012F0239 ( *(unsigned char *)&Glo012F0239 )
// Retail 0x012ED4FC is ?TheCRCParameterCheck@@3PAVCRCParameterCheck@@A
// (data_rows.csv); g_012ED4FC was only a pin nothing defines.
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
#define g_012ED4FC ( (void *)TheCRCParameterCheck )
extern "C" void bfmeRetailCritterDesyncLog() throw(...);

class GameLogic
{
public:
	Object *findObjectByID(ObjectID id);
};
extern GameLogic *TheGameLogic;

class AIUpdateInterface
{
public:
	void ignoreObstacle(const Object *obj);
	char m_prefix[8];
	Object *m_object;
	char m_pad0c[0x164 - 0x0c];
	ObjectID m_ignoreObstacleID;
};

void AIUpdateInterface::ignoreObstacle(const Object *obj)
{
	if (g_012F0239)
	{
		if (obj)
		{
			if (g_012ED4FC)
				((CritterLog)bfmeRetailCritterDesyncLog)(g_012ED4FC,
					"  CritterDesync - Critter %s(%d) set to ignore %s(%d)",
					getTemplate(m_object)->m_name.str(), m_object->getID(),
					getTemplate(obj)->m_name.str(), obj->getID());
		}
		else
		{
			Object *old = TheGameLogic->findObjectByID(m_ignoreObstacleID);
			if (old)
			{
				if (g_012ED4FC)
					((CritterLog)bfmeRetailCritterDesyncLog)(g_012ED4FC,
						"  CritterDesync - Critter %s(%d) set to ignore NOTHING. Was previously ignoring %s(%d)",
						getTemplate(m_object)->m_name.str(), m_object->getID(),
						getTemplate(obj)->m_name.str(), obj->getID(),
						getTemplate(old)->m_name.str(), old->getID());
			}
			else
			{
				void *sink = g_012ED4FC;
				if (sink)
					((CritterLog)bfmeRetailCritterDesyncLog)(sink,
						"  CritterDesync - Critter %s(%d) set to ignore NOTHING. Was previously ignoring NOTHING",
						getTemplate(m_object)->m_name.str(), m_object->getID(),
						getTemplate(obj)->m_name.str(), obj->getID());
			}
		}
	}
	m_ignoreObstacleID = obj ? obj->getID() : INVALID_ID;
}
