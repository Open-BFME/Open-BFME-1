// ?rva001CF8F0@Object@@QAEX_N@Z
// cl: /DNDEBUG /MD /EHsc-
// stlport
// Object status/model-condition helper at retail RVA 0x001CF8F0 (114 bytes).
// ObjectSetChanting is the named caller; the public Object method spelling is
// not recovered, so the implementation keeps an address-derived name.

#include <bitset>

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/Enums/ObjectStatusTypes.h"





// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameClient/DrawModule.h
class ModelConditionFlags
{
public:
	void set(Int bit)
	{
		m_bits[(UnsignedInt)bit >> 5] |= 1 << ((UnsignedInt)bit & 31);
	}
	UnsignedInt m_bits[3];
};

class Overridable
{
public:
	virtual ~Overridable();
	Overridable *m_nextOverride;
	const Overridable *getFinalOverride() const;
};

// The landed Thing::isKindOf view witnesses +0xC8 and dynamic indexing;
// ordinal 108 reads the fourth word. The full bitset extent is unknown.
class ThingTemplate : public Overridable
{
public:
	unsigned char m_pad08[0xc8 - 0x08];
	__forceinline Bool isKindOf(Int kind) const
	{
		const UnsignedInt ordinal = (UnsignedInt)kind;
		const UnsignedInt *word = reinterpret_cast<const UnsignedInt *>(
			reinterpret_cast<const char *>(this) + 0xc8 + 4 * (ordinal >> 5));
		return (*word & (1u << (ordinal & 31))) != 0;
	}
};

extern "C" void __identifier("?setStatus@Object@@QAEXABV?$BitFlags@$0FG@@@_N@Z")() throw(...);
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	__forceinline void applyRva1C7370(const ModelConditionFlags &flags, Bool set)
	{
		union { void (*symbol)(); void (Object::*member)(const ModelConditionFlags &, Bool); } call;
		call.symbol = &__identifier("?setStatus@Object@@QAEXABV?$BitFlags@$0FG@@@_N@Z");
		(this->*call.member)(flags, set);
	}
// Nothing defines this name; its pin is the five-byte ILT ?j_000307e7@@YAXXZ
// (game/gen_small/thunks_023.cpp, matched gen-thunk, target 0x005c7370), so bind it there.

	// Retail calls ILT 0x00031F7A, which jumps to the matched
	// Object::clearStatus(ObjectStatusTypes) at 0x00162CD0
	// (ObjectClearStatusType.cpp): build a one-bit status mask, setStatus(mask, false).
	void clearStatus(ObjectStatusTypes status);
	void rva001CF8F0(Bool flag);

private:
	void *m_vtable;
	ThingTemplate *m_template;
	unsigned char m_pad08[0x214 - 0x08];
	Object *m_containedBy;
};

void Object::rva001CF8F0(Bool flag)
{
	Object *object = this;
	for (;;)
	{
		if (flag)
		{
			ModelConditionFlags flags = {};
			flags.set(0x34);
			object->applyRva1C7370(flags, true);
		}
		else
		{
			object->clearStatus((ObjectStatusTypes)0x34);
		}

		object = object->m_containedBy;
		if (object == 0)
			return;
		ThingTemplate *thingTemplate = object->m_template;
		if (thingTemplate != 0 && thingTemplate->m_nextOverride != 0)
		{
			thingTemplate = const_cast<ThingTemplate *>(
				reinterpret_cast<const ThingTemplate *>(
					thingTemplate->m_nextOverride->getFinalOverride()));
		}
		if (!thingTemplate->isKindOf(108))
			return;
	}
}
