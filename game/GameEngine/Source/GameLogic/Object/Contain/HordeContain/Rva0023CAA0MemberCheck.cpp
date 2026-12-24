// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/GameLogic/Object
// Retail 0x0023CAA0 (570 bytes, thiscall, ret 4). Decides whether an object may
// join this horde: living, undisabled, same player, and either accepted by one of
// the two module filters, by its template name, or already resolved to another
// object whose template name this horde knows. The receiver is the secondary
// interface at +0xE4. The owner class is not proven, so it keeps the address
// token; the method name is the one the earlier attempt used.

#include "ascii_string.h"

typedef bool Bool;
typedef int Int;
typedef unsigned int UnsignedInt;

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Player;
enum KindOfType { Kind0023CAA0 = 11 };

#define THING_TU_MEMBERS \
	const ThingTemplate *getTemplate() const; \
	bool isKindOf(KindOfType) const;
#define OBJECT_TU_MEMBERS \
	Player *getControllingPlayer() const; \
	bool testStatus(int) const; \
	UnsignedInt testStatusWord(UnsignedInt bit) const { return m_status[1] & bit; } \
	UnsignedInt isDestroyed() const { return m_privateStatus & 1; } \
	ExperienceTracker *getTracker() { return m_experienceTracker; }
#include "object.h"

class BFMESelectionStatusBits
{
public:
	bool test(unsigned bit) const;
};

struct RvaC4390First;
class RvaC4390Second
{
public:
	RvaC4390First *resolve(int allowLookup);
};

struct Rva00238740Entry;
class Rva00238740Lookup
{
public:
	Rva00238740Entry *find(AsciiString name);
};

// Only the level at +0x28 is read here.
class Rva0023CAA0Tracker
{
public:
	Int getLevel() const { return m_level; }
	char m_unreconstructed00[0x28];
	Int m_level;							// +0x28
};

// Only the name at +0x20 is read here.
class Rva0023CAA0Template
{
public:
	const AsciiString &getName() const { return m_name; }
	char m_unreconstructed00[0x20];
	AsciiString m_name;						// +0x20
};

struct Rva0023CAA0Filter
{
	char m_unreconstructed[0x20];
};

struct Rva0023CAA0ModuleData
{
	char m_unreconstructed000[0x28C];
	Rva0023CAA0Filter m_firstFilter;		// +0x28C
	char m_unreconstructed2AC[4];
	Rva0023CAA0Filter m_secondFilter;		// +0x2B0
	bool m_acceptsNamedMember;				// +0x2D0
	AsciiString m_memberName;				// +0x2D4
};

class Rva0023CAA0Module
{
public:
	virtual void slot00();
	const Rva0023CAA0ModuleData *getModuleData() const { return m_moduleData; }
	Object *getObject() const { return m_object; }

protected:
	const Rva0023CAA0ModuleData *m_moduleData;	// +0x04
	Object *m_object;						// +0x08
	char m_unreconstructed0C[0xE4 - 0x0C];
};

class Rva0023CAA0Interface
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
	virtual void slot60(); virtual void slot64();
	virtual bool slot68(Object *candidate, Int count, const Rva0023CAA0Filter *filter, bool flag);
	virtual bool checkMember(Object *candidate);
};

class Rva0023CAA0Horde : public Rva0023CAA0Module, public Rva0023CAA0Interface
{
public:
	virtual bool checkMember(Object *candidate);

private:
	char m_unreconstructed0E8[0x1B4 - 0xE8];
	Int m_firstCount;						// +0x1B4
	char m_unreconstructed1B8[4];
	Int m_secondCount;						// +0x1BC
};

static inline const AsciiString &templateName(const Object *object)
{
	return reinterpret_cast<const Rva0023CAA0Template *>(object->getTemplate())->getName();
}

void rva0023CAA0Keep(void *);

bool Rva0023CAA0Horde::checkMember(Object *candidate)
{
	if (!candidate)
		return false;
	if (candidate->isDestroyed())
		return false;
	if (candidate->testStatusWord(0x4000000))
		return false;
	if (candidate->testStatusWord(0x20000000))
		return false;
	Object *const &us = getObject();
	if (getObject()->testStatusWord(0x20000000))
		return false;
	if (candidate->m_disabledMask)
		return false;
	if (reinterpret_cast<BFMESelectionStatusBits *>(candidate)->test(0xCF))
		return false;
	Object *resolved = reinterpret_cast<Object *>(
		reinterpret_cast<RvaC4390Second *>(candidate)->resolve(0));
	if (us->getControllingPlayer() != candidate->getControllingPlayer())
		return false;

	if (resolved == 0) {
		const Rva0023CAA0ModuleData *const data = getModuleData();
		if (slot68(candidate, m_firstCount, &data->m_firstFilter, false))
			return true;
		if (slot68(candidate, m_secondCount, &data->m_secondFilter, false)) {
			Object *const &owner = getObject();
			ExperienceTracker *const &tracker = owner->getTracker();
			if (reinterpret_cast<const Rva0023CAA0Tracker *>(tracker)->getLevel() <= 1)
				return true;
		}
		// One shared exit for the three tests keeps retail's separate true return.
		do {
			if (!data->m_acceptsNamedMember)
				break;
			if (!candidate->isKindOf(Kind0023CAA0))
				break;
			if (!(data->m_memberName == templateName(candidate)))
				break;
			return true;
		} while (0);
		return false;
	} else {
		Object *owner = us;
		// Emits nothing; keeps the owner in its own stack slot.
		_ReadWriteBarrier();
		if (!owner || resolved == owner)
			return false;
		AsciiString name;
		if (0)
			rva0023CAA0Keep(&name);
		name.set(templateName(resolved));
		if (resolved)
			if (reinterpret_cast<Rva00238740Lookup *>(this)->find(name) == 0
				|| resolved->testStatus(2) || resolved->testStatus(3)
				|| owner->testStatus(2) || owner->testStatus(3))
				return false;
	}
	return true;
}
