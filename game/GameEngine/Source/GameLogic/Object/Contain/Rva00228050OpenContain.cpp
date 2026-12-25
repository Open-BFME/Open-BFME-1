// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
//
// OpenContain primary vtable slot +0x48 at retail RVA 0x00228050: sends every
// contained object of kind 33 whose controlling player differs from the given
// object's out of the container, after marking its StealthUpdate as
// detected. The method name is not recovered.

#include <bitset>
#include <list>

typedef bool Bool;
typedef unsigned int UnsignedInt;

enum NameKeyType { NAMEKEY_INVALID = 0 };
enum CommandSourceType { CMD_FROM_PLAYER = 0, CMD_FROM_SCRIPT, CMD_FROM_AI };

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};

extern NameKeyGenerator *TheNameKeyGenerator;

#define NAMEKEY(x) (TheNameKeyGenerator->nameToKey(x))

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *m_vtable;
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	// The real bitset test matters: a plain mask test makes VC7.1 share the
	// constant 1 of the static-local guard below.
	Bool isKindOf(int kind) const { return m_kindOf.test(kind); }

	unsigned char m_unreconstructed_008[0xC8 - 8];
	mutable _STL::bitset<192> m_kindOf;			// +0xC8
};

// An override-following template reference.
class ThingTemplateRef
{
public:
	operator const ThingTemplate *() const
	{
		if (!m_thingTemplate)
			return 0;
		if (!m_thingTemplate->m_nextOverride)
			return m_thingTemplate;
		return (const ThingTemplate *)m_thingTemplate->m_nextOverride->getFinalOverride();
	}

private:
	const ThingTemplate *m_thingTemplate;
};

class StealthUpdate
{
public:
	void markAsDetected(UnsignedInt numFrames, Bool propagate);
};

class Module;
class Player;
class Object;

class AICommandInterface
{
public:
	void aiExit(Object *objectToExit, CommandSourceType cmdSource);
};

class AIUpdateInterface
{
public:
	AICommandInterface *getCommandInterface() { return (AICommandInterface *)((char *)this + 0x20); }
};

class Object
{
public:
	void *m_vtable;
	ThingTemplateRef m_template;
	unsigned char m_unreconstructed_008[0x204 - 8];
	AIUpdateInterface *m_ai;					// +0x204

	Player *getControllingPlayer() const;
	AIUpdateInterface *getAI() const { return m_ai; }
	const ThingTemplate *getTemplate() const { return m_template; }
	Bool isKindOf(int kind) const { return getTemplate()->isKindOf(kind); }

protected:
	Module *findModule(NameKeyType key) const;
	friend class Rva00228050OpenContain;
};

typedef _STL::list<Object *> ContainedItemsList;

class ContainInterface00228050
{
public:
#define S(n) virtual void slot##n();
	S(00) S(01) S(02) S(03) S(04) S(05) S(06) S(07) S(08) S(09) S(10) S(11)
	S(12) S(13) S(14) S(15) S(16) S(17) S(18) S(19) S(20) S(21) S(22) S(23)
	S(24) S(25) S(26) S(27) S(28) S(29) S(30) S(31) S(32) S(33) S(34) S(35)
#undef S
	virtual void removeFromContain(Object *obj, Bool exposeStealthUnits);	// +0x90
};

class Rva00228050OpenContain
{
public:
	Bool method(Object *other);

private:
	Object *getObject() { return m_object; }

	unsigned char m_unreconstructed_000[8];
	Object *m_object;							// +0x08
	unsigned char m_unreconstructed_00c[0x20 - 0x0c];
	ContainInterface00228050 m_containInterface;		// +0x20
	unsigned char m_unreconstructed_024[0x38 - 0x24];
	ContainedItemsList m_containList;			// +0x38
};

// ?method@Rva00228050OpenContain@@QAE_NPAVObject@@@Z
Bool Rva00228050OpenContain::method(Object *other)
{
	for (ContainedItemsList::iterator it = m_containList.begin(); it != m_containList.end(); )
	{
		Object *rider = *it;
		++it;
		if (rider->getControllingPlayer() != other->getControllingPlayer() && rider->isKindOf(33))
		{
			if (rider->getAI())
			{
				static const NameKeyType key_StealthUpdate = NAMEKEY("StealthUpdate");
				StealthUpdate *stealth = (StealthUpdate *)rider->findModule(key_StealthUpdate);
				if (stealth)
					stealth->markAsDetected(0, true);
				rider->getAI()->getCommandInterface()->aiExit(getObject(), CMD_FROM_AI);
			}
			else
			{
				m_containInterface.removeFromContain(rider, true);
			}
		}
	}
	return true;
}
