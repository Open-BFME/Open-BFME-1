// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
#define _STLP_NO_EXCEPTIONS 1
#include <vector>
// readable body of ?clearRemovableForConstruction@BuildAssistant@@: game/GameEngine/Source/Common/System/BuildAssistant.cpp

// BuildAssistant::clearRemovableForConstruction, retail 0x000FF4D0 (438 bytes).
//
// BFME inlines the collision iterator query, the whole of
// isRemovableForConstruction (its own out-of-line copy is matched at
// 0x000FE5D0) and the iterator release into this one body, so the vendored
// Zero Hour headers cannot be included: they carry a different Object layout.
// The offsets used here are BFME's own.  ThingTemplate::m_kindof is an array
// of three dwords at +0xc8, so KINDOF_SHRUBBERY is bit 6 of the first word,
// KINDOF_CLEARED_BY_BUILD bit 18 of the second, KINDOF_ALWAYS_SELECTABLE bit
// 25 of the second and KINDOF_INERT bit 24 of the third.  Object's
// effectively-dead flag is the low bit of the status byte at +0x344.

#include "../../../Include/Common/ScalarTypes.h"




#define NULL 0

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameCommon.h
#include "../../../../Libraries/Include/Lib/Coord3D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *_vptr;
	Overridable *m_nextOverride;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GeometryInfo.h
class GeometryInfo
{
public:
	Real getBoundingSphereRadius() const
	{
		return m_boundingSphereRadius;
	}

private:
	unsigned char m_pad[0x14];
	Real m_boundingSphereRadius;
};

enum KindOfMask
{
	KINDOF_SHRUBBERY_MASK = 0x00000040,
	KINDOF_CLEARED_BY_BUILD_MASK = 0x00040000,
	KINDOF_ALWAYS_SELECTABLE_MASK = 0x02000000,
	KINDOF_INERT_MASK = 0x01000000
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class ThingTemplate : public Overridable
{
public:
	// The kind flags live in three words at +0xc8.  KINDOF_SHRUBBERY is index
	// 6 of the first word, KINDOF_CLEARED_BY_BUILD index 18 and
	// KINDOF_ALWAYS_SELECTABLE index 25 of the second, KINDOF_INERT index 24
	// of the third.  Retail tests the word against the literal mask.
	UnsignedInt getKindOfWord(Int word) const
	{
		return m_kindof[word];
	}

	const GeometryInfo *getTemplateGeometryInfo() const
	{
		return &m_geometryInfo;
	}

private:
	unsigned char m_pad[0x58];
	GeometryInfo m_geometryInfo;
	unsigned char m_pad2[0x50];
	UnsignedInt m_kindof[3];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Thing.h
class Thing
{
public:
	const ThingTemplate *getTemplateLocal() const
	{
		const ThingTemplate *tmpl = m_template;
		if (tmpl != 0 && tmpl->m_nextOverride != 0)
			tmpl = static_cast<const ThingTemplate *>(
				tmpl->m_nextOverride->getFinalOverride());
		return tmpl;
	}

private:
	void *_vptr;
	const ThingTemplate *m_template;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object : public Thing
{
public:
	UnsignedInt getKindOfWord(Int word) const
	{
		return getTemplateLocal()->getKindOfWord(word);
	}

	UnsignedInt getStatusBits() const
	{
		return *reinterpret_cast<const unsigned char *>(
			reinterpret_cast<const char *>(this) + 0x344);
	}
};

// The result wrapper points to this vector payload and its ownership count.
struct SimpleObjectIteratorClump
{
    Int m_valueBits;
    Int m_distanceBits;
};

struct SimpleObjectIterator
{
    _STL::vector<SimpleObjectIteratorClump> m_entries;
    SimpleObjectIteratorClump *m_cursor;
    Int m_refCount;
};

struct BfmeWideResult
{
public:
    SimpleObjectIterator *m_mpo;
    BfmeWideResult();
    BfmeWideResult(const BfmeWideResult &that);

    Object *next(void) const
    {
        if (m_mpo->m_cursor == m_mpo->m_entries.end())
            return NULL;
        SimpleObjectIteratorClump *cursor = m_mpo->m_cursor;
        Object *object = reinterpret_cast<Object *>(cursor->m_valueBits);
        ++cursor;
        m_mpo->m_cursor = cursor;
        return object;
    }

    ~BfmeWideResult()
    {
        if (--m_mpo->m_refCount == 0)
            delete m_mpo;
    }
};

extern "C" const int __identifier("??_7PartitionFilter@@6B@")[];
extern "C" const int __identifier("??_7PartitionFilterWouldCollide@@6B@")[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/PartitionManager.h
class PartitionFilter
{
public:
	PartitionFilter() : m_base(0) { m_vptr = const_cast<int *>(__identifier("??_7PartitionFilter@@6B@")); }
	PartitionFilter(void *vptr) : m_base(0) { m_vptr = vptr; }
	~PartitionFilter() { m_vptr = const_cast<int *>(__identifier("??_7PartitionFilter@@6B@")); }

private:
	void *m_vptr;
	UnsignedInt m_base;
};

class PartitionFilterWouldCollide : public PartitionFilter
{
public:
	PartitionFilterWouldCollide(const Coord3D &pos, const GeometryInfo *geometry,
		Real angle, Bool desired)
		: PartitionFilter(const_cast<int *>(__identifier("??_7PartitionFilterWouldCollide@@6B@")))
	{
		m_position.x = pos.x;
		m_position.y = pos.y;
		m_position.z = pos.z;
		m_geometry = geometry;
		m_angle = angle;
		m_desired = desired;
	}

	operator Int()
	{
		return (Int)this;
	}

private:
	Coord3D m_position;
	const GeometryInfo *m_geometry;
	Real m_angle;
	Bool m_desired;
};

#include "../../../Include/Common/Enums/DistanceCalculationType.h"







class PartitionManager
{
};

class BfmeWideForwardC
{
private:
    unsigned char m_pad[0x0c];
    void *m_source;

public:
    BfmeWideResult bfmeForwardWideC(Int a, Real b, Int c, Int d, Int e);
};

class GameLogic
{
public:
	void destroyObject(Object *obj);
};

extern PartitionManager *ThePartitionManager;
extern GameLogic *TheGameLogic;

// The Zero Hour spelling of the query, inlined into the one caller: the filter
// belongs to this scope, so retail destroys it after the handle it fills is
// already live.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/BuildAssistant.h
class BuildAssistant
{
protected:
	void clearRemovableForConstruction(const ThingTemplate *whatToBuild,
		const Coord3D *pos, Real angle);
};

// ?clearRemovableForConstruction@BuildAssistant@@IAEXPBVThingTemplate@@PBUCoord3D@@M@Z
void BuildAssistant::clearRemovableForConstruction(const ThingTemplate *whatToBuild,
	const Coord3D *pos, Real angle)
{
	const BfmeWideResult &found =
		((BfmeWideForwardC *)ThePartitionManager)->bfmeForwardWideC(
			(Int)pos,
			whatToBuild->getTemplateGeometryInfo()->
				getBoundingSphereRadius() * 1.1f,
			FROM_BOUNDINGSPHERE_3D,
			PartitionFilterWouldCollide(*pos,
				whatToBuild->getTemplateGeometryInfo(), angle, true),
			0);
	Object *them;
	while ((them = found.next()) != NULL)
	{
		// UI feedback objects (always selectable) never get destroyed by
		// construction, and neither does anything isRemovableForConstruction
		// turns down.
		if ((them->getKindOfWord(2) & KINDOF_INERT_MASK) != 0)
			continue;

		if ((them->getKindOfWord(0) & KINDOF_SHRUBBERY_MASK) == 0
			&& (them->getKindOfWord(1) & KINDOF_CLEARED_BY_BUILD_MASK) == 0
			&& (them->getStatusBits() & 1) == 0)
			continue;

		if ((them->getKindOfWord(1) & KINDOF_ALWAYS_SELECTABLE_MASK) != 0)
			continue;

		TheGameLogic->destroyObject(them);
	}

}
