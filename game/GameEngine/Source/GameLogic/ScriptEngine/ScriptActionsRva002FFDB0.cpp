// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x002FFDB0 (843 B): the UPGRADE_NEAREST_WALL script action. It finds a
// castle's anchor object, takes the first structure within 1000 units that has
// the given type (or is in the given type list) and can still take the upgrade,
// applies the upgrade and optionally names the structure. BFME 2 has the same
// routine at 0x003C739D (ScriptActions.cpp in open-bfme-2).
//
// The name check spells isEmpty's body inline, and the "not found" exit is an
// early return; both carry retail's block order.

#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include <bitset>

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/Enums/KindOfType.h"
#include "../../../Include/Common/Enums/DistanceCalculationType.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "ascii_string.h"

template <>
inline bool StringBase<char>::isEmpty() const
{
	return m_data == 0 || m_data->length == 0;
}

enum NameKeyType
{
	NAMEKEY_INVALID = 0
};

class Object;
class Module;
class ThingTemplate;
class UpgradeTemplate;
class Xfer;

class ScriptActionParameter
{
public:
	const AsciiString &getString() const { return m_string; }

private:
	UnsignedByte m_beforeString[0x10];
	AsciiString m_string;
};

class ObjectTypes
{
private:
	AsciiString m_listName;
	_STL::vector<AsciiString> m_objectTypes;

protected:
	virtual void crc(Xfer *xfer);
	virtual void xfer(Xfer *xfer);
	virtual void loadPostProcess(void);

public:
	unsigned int getListSize(void) const { return m_objectTypes.size(); }
	AsciiString getNthInList(int index) const;
};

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
	virtual ObjectTypes *getObjectTypes(const AsciiString &name);
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual Object *getUnitNamed(ScriptActionParameter *parameter);

	void assignUnitReference(const AsciiString &name, Object *object);
};

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};

class UpgradeCenter
{
public:
	const UpgradeTemplate *findUpgrade(const AsciiString &name) const;
};

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

class ThingFactory;

class Overridable
{
public:
	virtual ~Overridable();
	const Overridable *getFinalOverride() const;

	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	Bool isEquivalentTo(const ThingTemplate *other) const;
};

class Thing
{
public:
	const ThingTemplate *getTemplate() const
	{
		const ThingTemplate *tmpl = m_template;
		if (tmpl == 0)
			return 0;
		if (tmpl->m_nextOverride)
			tmpl = (const ThingTemplate *)tmpl->m_nextOverride->getFinalOverride();
		return tmpl;
	}
	const Coord3D *getPosition() const { return &m_cachedPos; }

private:
	void *_vptr;
	const ThingTemplate *m_template;
	UnsignedByte m_transform[0x30];
	Coord3D m_cachedPos;
};

class Object : public Thing
{
public:
	Module *findModuleByKey(NameKeyType key) const { return findModule(key); }
	Bool affectedByUpgrade(const UpgradeTemplate *upgrade) const;
	Bool hasUpgrade(const UpgradeTemplate *upgrade) const;
	void giveUpgrade(const UpgradeTemplate *upgrade);

protected:
	Module *findModule(NameKeyType key) const;
};

class NearestTemplate0036FE10
{
public:
	void *find(const AsciiString &name);
};

template <int NUMBITS>
class BitFlags
{
public:
	enum BogusInitType
	{
		kInit = 0
	};

	BitFlags() {}
	BitFlags(BogusInitType k, Int idx1);

private:
	_STL::bitset<NUMBITS> m_bits;
};

typedef BitFlags<192> KindOfMaskType;

// Retail builds this mask through ILT 0x00008D0F, the alternate thunk to the
// one-index BitFlags<192> constructor copy 0x000C4B00, not the canonical
// 0x001C5450. This TU-only subclass binds that thunk.
class KindOfMaskTypeAltThunk : public KindOfMaskType
{
public:
	KindOfMaskTypeAltThunk(BogusInitType, Int bit);
};
#pragma comment(linker, "/alternatename:??0KindOfMaskTypeAltThunk@@QAE@W4BogusInitType@?$BitFlags@$0MA@@@H@Z=?j_00008d0f@@YAXXZ")
extern const KindOfMaskType KINDOFMASK_NONE;

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;

	PartitionFilter *link(PartitionFilter *next);

	PartitionFilter *m_next;
};

class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	__declspec(noinline) PartitionFilterAcceptByKindOf(
		const KindOfMaskType &mustBeSet, const KindOfMaskType &mustBeClear)
		: m_mustBeSet(mustBeSet), m_mustBeClear(mustBeClear) {}
	virtual bool Allow(const Object &) const;

	KindOfMaskType m_mustBeSet;
	KindOfMaskType m_mustBeClear;
};

class Rva0025ED50RootFilter : public PartitionFilter
{
public:
	Rva0025ED50RootFilter() {}
	virtual bool Allow(const Object &) const;
};

struct SimpleObjectIteratorClump
{
	Object *m_object;
	Int m_distanceBits;
};

struct SimpleObjectIterator
{
	_STL::vector<SimpleObjectIteratorClump> m_entries;
	SimpleObjectIteratorClump *m_cursor;
	Int m_refCount;
};

struct BfmeIterEntry { Object *m_obj; void *m_extra; };
struct BfmeObjectIterator { _STL::vector<BfmeIterEntry> m_entries; BfmeIterEntry *m_cur; int m_refCount; };

struct BfmeWideResult
{
	SimpleObjectIterator *m_mpo;
	BfmeWideResult();
	BfmeWideResult(const BfmeWideResult &that);
	~BfmeWideResult()
	{
		if (--m_mpo->m_refCount == 0)
			::delete reinterpret_cast<BfmeObjectIterator *>(m_mpo);
	}

	Object *next() const
	{
		if (m_mpo->m_cursor == m_mpo->m_entries.end())
			return 0;
		SimpleObjectIteratorClump *cursor = m_mpo->m_cursor;
		Object *object = cursor->m_object;
		++cursor;
		m_mpo->m_cursor = cursor;
		return object;
	}
};

class PartitionManager;
class BfmeWideForwardC
{
private:
	UnsignedByte m_pad[0x0c];
	void *m_source;

public:
	BfmeWideResult bfmeForwardWideC(Int a, Real b, Int c, Int d, Int e);
};

extern PartitionManager *ThePartitionManager;

extern ScriptEngine *TheScriptEngine;
extern NameKeyGenerator *TheNameKeyGenerator;
extern UpgradeCenter *TheUpgradeCenter;
extern ThingFactory *TheThingFactory;

class ScriptActions
{
protected:
	void doUpgradeNearestWallRva002FFDB0(ScriptActionParameter *baseName,
		ScriptActionParameter *upgradeName, ScriptActionParameter *typeName,
		ScriptActionParameter *anchorName, ScriptActionParameter *unitName);
};

void ScriptActions::doUpgradeNearestWallRva002FFDB0(ScriptActionParameter *baseName,
	ScriptActionParameter *upgradeName, ScriptActionParameter *typeName,
	ScriptActionParameter *anchorName, ScriptActionParameter *unitName)
{
	Object *base = TheScriptEngine->getUnitNamed(baseName);
	if (!base)
		return;
	static NameKeyType castleKey = TheNameKeyGenerator->nameToKey("CastleBehavior");
	Module *castle = base->findModuleByKey(castleKey);
	if (!castle)
		return;
	Object *anchor = (Object *)((NearestTemplate0036FE10 *)castle)->find(anchorName->getString());
	if (!anchor)
		return;
	const UpgradeTemplate *upgrade = TheUpgradeCenter->findUpgrade(upgradeName->getString());
	if (!upgrade)
		return;

	const ThingTemplate *wanted = 0;
	ObjectTypes *types = TheScriptEngine->getObjectTypes(typeName->getString());
	if (!types)
	{
		wanted = reinterpret_cast<BfmeThingFactory *>(TheThingFactory)->findTemplate(typeName->getString());
		if (!wanted)
			return;
	}

	Object *them;
	BfmeWideResult hits = ((BfmeWideForwardC *)ThePartitionManager)->bfmeForwardWideC(
		(Int)anchor->getPosition(), 1000.0f, FROM_CENTER_2D,
		(Int)PartitionFilterAcceptByKindOf(
			KindOfMaskTypeAltThunk(KindOfMaskType::kInit, KINDOF_STRUCTURE),
			KINDOFMASK_NONE).link(&Rva0025ED50RootFilter()), 1);
	while ((them = hits.next()) != 0)
	{
		if (!them->affectedByUpgrade(upgrade))
			continue;
		if (them->hasUpgrade(upgrade))
			continue;
		const ThingTemplate *tmpl = them->getTemplate();
		Bool matched = true;
		if (wanted)
			matched = wanted->isEquivalentTo(tmpl);
		else if (types)
		{
			matched = false;
			for (UnsignedInt i = 0; i < types->getListSize(); ++i)
			{
				const ThingTemplate *candidate = reinterpret_cast<BfmeThingFactory *>(TheThingFactory)->findTemplate(types->getNthInList(i));
				if (candidate && candidate->isEquivalentTo(tmpl))
				{
					matched = true;
					break;
				}
			}
		}
		if (matched)
			break;
	}
	if (!them)
		return;
	them->giveUpgrade(upgrade);
	AsciiString name = unitName->getString();
	if (!name.isEmpty())
		TheScriptEngine->assignUnitReference(name, them);
}
