// cl: /O2 /Ob2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// BFME's SpawnBehavior keeps its primary object/module pointers at +0x08 and
// +0x04.  This TU-local view leaves the shared behavior headers untouched.

#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

template <> inline int StringBase<char>::compare(const StringBase<char> &other) const
{
	const int len = other.m_data ? other.m_data->length : 0;
	const char *data = other.m_data ? other.m_data->data : "";
	const int myLen = m_data ? m_data->length : 0;
	const char *myData = m_data ? m_data->data : "";
	const int result = memcmp(myData, data, myLen < len ? myLen : len);
	return result != 0 ? result : myLen - len;
}

class Object;

class ThingTemplate;

class Player
{
public:
	void iterateObjects(void (__cdecl *callback)(Object *, void *), void *userData) const;
};

class Object
{
public:
	Player *getControllingPlayer() const;
};

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

class ThingFactory;

extern ThingFactory *TheThingFactory;

extern int __cdecl findClosestOrphan(Object *object, void *userData);

class Rva0020B860SpawnBehaviorModuleData
{
public:
    class NameVector
    {
    public:
        AsciiString *begin() const { return m_begin; }
        AsciiString *end() const { return m_end; }

    private:
        AsciiString *m_begin;
        AsciiString *m_end;
        AsciiString *m_capacity;
    };

private:
	unsigned char m_pad00[0x20];

public:
	NameVector m_spawnTemplateNameData;
};

class Rva0020B860ObjectModule
{
protected:
       void *m_vtable;
       const Rva0020B860SpawnBehaviorModuleData *m_moduleData;
       Object *m_object;
};

class Rva0020B860UpdateModule : public Rva0020B860ObjectModule
{
public:
	Object *getObject()
	{
		return m_object;
	}

	const Rva0020B860SpawnBehaviorModuleData *getSpawnBehaviorModuleData()
	{
		return m_moduleData;
	}
};

class SpawnBehavior : public Rva0020B860UpdateModule
{
private:
	// ?reclaimOrphanSpawn@SpawnBehavior@@AAEPAVObject@@XZ
	Object *reclaimOrphanSpawn();
};

#define BIG_DISTANCE 99999999.9f

class OrphanData
{
public:
	const ThingTemplate *m_matchTemplate;
	Object *m_source;
	Object *m_closest;
	Real m_closestDistSq;
};

// ?reclaimOrphanSpawn@SpawnBehavior@@AAEPAVObject@@XZ
Object *SpawnBehavior::reclaimOrphanSpawn()
{
	Player *player = getObject()->getControllingPlayer();
	const Rva0020B860SpawnBehaviorModuleData *md = getSpawnBehaviorModuleData();
	OrphanData orphanData = { 0, 0, 0, BIG_DISTANCE };
	AsciiString prevName("");
	for (AsciiString *tempName = md->m_spawnTemplateNameData.begin();
		tempName != md->m_spawnTemplateNameData.end(); ++tempName)
	{
		if (prevName.StringBase<char>::compare(*tempName))
			continue;
		orphanData.m_matchTemplate = reinterpret_cast<BfmeThingFactory *>(TheThingFactory)->findTemplate(*tempName);
		orphanData.m_source = getObject();
		orphanData.m_closest = 0;
		orphanData.m_closestDistSq = BIG_DISTANCE;
		player->iterateObjects(
			(void (__cdecl *)(Object *, void *))findClosestOrphan,
			&orphanData);
		prevName = *tempName;
	}
	return orphanData.m_closest;
}
