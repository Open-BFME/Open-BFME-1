// The matched DestroyEnvironmentUpdate::update at 0x0028D2D0 calls this no-argument helper and stores its return as an ObjectID.
// This file sits beside that caller and keeps the address-derived function name because no class owner is proven.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/bfmekindof /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include "PreRTS.h"
#include "Common/KindOf.h"

// KindOf.cpp defines this mask as BitFlags<192>; bind to that object.
extern "C" KindOfMaskType __identifier("?KINDOFMASK_NONE@@3V?$BitFlags@$0MA@@@B");
#define KINDOFMASK_NONE __identifier("?KINDOFMASK_NONE@@3V?$BitFlags@$0MA@@@B")

class Object;
typedef BitFlags<192> Rva0028D0C0KindOfMask;

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;
	PartitionFilter *m_next;
};

class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	PartitionFilterAcceptByKindOf(const Rva0028D0C0KindOfMask &,
		const Rva0028D0C0KindOfMask &);
	virtual ~PartitionFilterAcceptByKindOf() {}
	virtual bool Allow(const Object &) const;
	Rva0028D0C0KindOfMask m_mustBeSet;
	Rva0028D0C0KindOfMask m_mustBeClear;
};

class BehaviorModuleInterface
{
public:
	virtual void *slot00() = 0; virtual void *slot01() = 0;
	virtual void *slot02() = 0; virtual void *slot03() = 0;
	virtual void *slot04() = 0; virtual void *slot05() = 0;
	virtual void *slot06() = 0; virtual void *slot07() = 0;
	virtual void *slot08() = 0; virtual void *slot09() = 0;
	virtual void *slot10() = 0; virtual void *slot11() = 0;
	virtual void *slot12() = 0; virtual void *slot13() = 0;
	virtual void *slot14() = 0; virtual void *slot15() = 0;
	virtual void *slot16() = 0; virtual void *slot17() = 0;
	virtual void *slot18() = 0; virtual void *slot19() = 0;
	virtual void *slot20() = 0; virtual void *slot21() = 0;
	virtual void *slot22() = 0; virtual void *slot23() = 0;
	virtual void *slot24() = 0; virtual void *slot25() = 0;
	virtual void *slot26() = 0; virtual void *slot27() = 0;
	virtual void *slot28() = 0; virtual void *slot29() = 0;
	virtual void *slot30() = 0;
};

class BehaviorModulePrimary
{
	virtual void primarySlot();
	unsigned int word04;
	unsigned int word08;
};

class BehaviorModule : public BehaviorModulePrimary, public BehaviorModuleInterface
{
};

class Object
{
public:
	unsigned char prefix[0x74];
	UnsignedInt id;
	unsigned char middle[0x1f0 - 0x78];
	BehaviorModule **behaviors;
};

struct Rva0028D0C0IterEntry
{
	Object *object;
	UnsignedInt word04;
};

struct Rva0028D0C0IterData
{
	std::vector<Rva0028D0C0IterEntry> entries;
	Rva0028D0C0IterEntry *current;
	Int references;
};

struct BfmeResultA
{
	Rva0028D0C0IterData *value;
	BfmeResultA();
	BfmeResultA(const BfmeResultA &);
	~BfmeResultA()
	{
		if (--value->references == 0)
			delete value;
	}
	Object *next(Object *&object)
	{
		if (value->current == value->entries.end())
			return 0;
		object = (value->current++)->object;
		return object;
	}
};

class PartitionManagerImpl;

class BfmeResultForwardB
{
	unsigned char m_padding[0x0C];
	PartitionManagerImpl *m_source;

public:
	BfmeResultA bfmeForwardResultB(int value);
};

class PartitionManager;
extern PartitionManager *ThePartitionManager;

int __cdecl rva0028D0C0()
{
	BfmeResultA iterator =
		((BfmeResultForwardB *)ThePartitionManager)->bfmeForwardResultB(
			(int)&PartitionFilterAcceptByKindOf(
				Rva0028D0C0KindOfMask(Rva0028D0C0KindOfMask::kInit, 100),
				*reinterpret_cast<const Rva0028D0C0KindOfMask *>(
					&KINDOFMASK_NONE)));

	Object *object;
	while (iterator.next(object))
	{
		for (BehaviorModule **module = object->behaviors; *module; ++module)
		{
			if ((*module)->slot30())
				return object->id;
		}
	}
	return 0;
}
