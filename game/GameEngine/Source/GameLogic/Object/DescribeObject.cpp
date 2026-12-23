// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// DescribeObject, retail 0x001C4310, 575 bytes: the debug text for an object, built
// from its ID, script name, template name and owning player. Zero Hour's Object.cpp
// has the same formats; BFME adds the player's index and display name, and falls
// back to 0 and "<unknown>" when nobody controls the object. The BFME 2 reference has
// the same function in its Object.cpp.
#include "ascii_string.h"
#include "unicode_string.h"

// The empty test and the wide string's destructor expand inline here.
template <class T>
inline bool StringBase<T>::isNotEmpty() const
{
	return m_data && m_data->length != 0;
}

inline UnicodeString::~UnicodeString()
{
	((StringBase<unsigned short> *)this)->~StringBase<unsigned short>();
}

typedef int Int;
typedef int ObjectID;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	const Overridable *getFinalOverride(void) const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

private:
	void *m_vtable;
	const Overridable *m_nextOverride;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Override.h
template <class T> class OVERRIDE
{
public:
	const T *operator->(void) const
	{
		if (!m_overridable)
			return 0;
		return (const T *)m_overridable->getFinalOverride();
	}
	const T *operator*(void) const
	{
		if (!m_overridable)
			return 0;
		return (const T *)m_overridable->getFinalOverride();
	}
	operator const T *(void) const { return operator*(); }

private:
	const T *m_overridable;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class ThingTemplate : public Overridable
{
public:
	const AsciiString &getName(void) const { return m_nameString; }

private:
	unsigned char m_unreconstructed_08[0x18];
	AsciiString m_nameString;		// +0x20
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Player.h
class Player
{
public:
	UnicodeString getPlayerDisplayName(void);
	Int getPlayerIndex(void) const { return m_playerIndex; }

private:
	unsigned char m_unreconstructed_00[0x24];
	Int m_playerIndex;		// +0x24
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Team.h
class Team
{
public:
	Player *getControllingPlayer(void) const;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	Player *getControllingPlayer(void) const
	{
		return m_team ? m_team->getControllingPlayer() : 0;
	}
	ObjectID getID(void) const { return m_id; }
	const AsciiString &getName(void) const { return m_name; }
	const ThingTemplate *getTemplate(void) const { return m_template; }

private:
	void *m_vtable;
	OVERRIDE<ThingTemplate> m_template;		// +0x04
	unsigned char m_unreconstructed_08[0x74 - 0x08];
	ObjectID m_id;					// +0x74
	unsigned char m_unreconstructed_78[0x84 - 0x78];
	AsciiString m_name;				// +0x84
	unsigned char m_unreconstructed_88[0x23c - 0x88];
	Team *m_team;					// +0x23C
};

// ?DescribeObject@@YA?AVAsciiString@@PBVObject@@@Z
AsciiString DescribeObject(const Object *obj)
{
	if (!obj)
		return "<No Object>";

	Player *player = obj->getControllingPlayer();
	AsciiString ret;

	if (obj->getName().isNotEmpty())
	{
		ret.format("Object %d (%s) [%s, owned by player %d (%ls)]",
			obj->getID(), obj->getName().str(), obj->getTemplate()->getName().str(),
			player ? player->getPlayerIndex() : 0,
			player ? player->getPlayerDisplayName().str() : L"<unknown>");
	}
	else
	{
		ret.format("Object %d [%s, owned by player %d (%ls)]",
			obj->getID(), obj->getTemplate()->getName().str(),
			player ? obj->getControllingPlayer()->getPlayerIndex() : 0,
			player ? obj->getControllingPlayer()->getPlayerDisplayName().str() : L"<unknown>");
	}

	return ret;
}
