// cl: /O2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/Common/System
// stlport
// GameLogic::xferObjectTOC at retail 0x00390400 (439 bytes, ret 4), the Zero
// Hour twin in GameLogic.cpp. tools/ilt_oracle.py confirms the decorated name
// ?xferObjectTOC@GameLogic@@AAEXAAVXfer@@@Z: BFME passes the Xfer by
// reference (the Zero Hour pointer spelling is contradicted, and the same
// reference repair is the only one that fits GameClient::xferDrawableTOC's
// slot too). The TOC list at this+0x1AC is the one the matched
// GameLogic::findTOCEntryByName (0x00388AC0) walks and GameLogic::addTOCEntry
// (0x00390320) appends to; the object list at this+0xA8 is the one the
// matched GameLogic::getFirstObject (0x00383090) returns, which retail
// inlines here; Object::m_next at +0x88. Same body as the matched
// GameClient::xferDrawableTOC (0x00431DC0) without the drawable filter.
// Thing::getTemplate is the native OVERRIDE<ThingTemplate> read over the
// inline recursive Overridable::getFinalOverride (ILT 0x000022BB); a
// hand-written override walk moves `this`, the 0/1 constants and the
// object pointer to other callee-saved registers.

#include <list>
#include "ascii_string.h"
#include "../../../../Libraries/Source/xfer/xfer.h"

#include "../../../Include/Common/ScalarTypes.h"

class Overridable
{
public:
	const Overridable *getFinalOverride() const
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
	const AsciiString &getName() const
	{
		return *(const AsciiString *)((const char *)this + 0x20);
	}
};

template <class T> class OVERRIDE
{
public:
	__inline const T *operator*() const;
	__inline operator const T*() const;

private:
	const T *m_overridable;
};

template <class T>
const T *OVERRIDE<T>::operator*() const
{
	if (!m_overridable)
		return 0;
	return (T *)m_overridable->getFinalOverride();
}

template <class T>
OVERRIDE<T>::operator const T*() const
{
	return operator*();
}

class Thing
{
public:
	const ThingTemplate *getTemplate() const { return m_template; }

	void *m_vtable;
	OVERRIDE<ThingTemplate> m_template;
};

class Object : public Thing
{
public:
	Object *getNextObject() const { return m_next; }

	char m_pad08[0x80];
	Object *m_next;		// +0x88
};

class GameLogic
{
public:
	struct ObjectTOCEntry
	{
		AsciiString name;
		UnsignedShort id;
	};
	typedef std::list<ObjectTOCEntry> ObjectTOCList;
	typedef ObjectTOCList::iterator ObjectTOCListIterator;

private:
	void **m_vtable;
	char m_pad04[0xA4];
	Object *m_objList;				// +0xA8
	char m_padAC[0x100];
	ObjectTOCList m_objectTOC;		// +0x1AC

	void addTOCEntry(AsciiString name, UnsignedShort id);
	ObjectTOCEntry *findTOCEntryByName(AsciiString name);
	void xferObjectTOC(Xfer &xfer);
};

void GameLogic::xferObjectTOC(Xfer &xfer)
{
	{
		Xfer::Version version;
		version.data[0] = 1;
		version.data[1] = 1;
		xfer == version;
	}

	m_objectTOC.clear();

	UnsignedInt tocCount = 0;
	if (xfer.IsStoring())
	{
		AsciiString templateName;

		for (Object *obj = m_objList; obj; obj = obj->getNextObject())
		{
			templateName = obj->getTemplate()->getName();

			if (findTOCEntryByName(templateName) != 0)
				continue;

			addTOCEntry(obj->getTemplate()->getName(), ++tocCount);
		}

		xfer == tocCount;

		ObjectTOCListIterator it;
		ObjectTOCEntry *entry;
		for (it = m_objectTOC.begin(); it != m_objectTOC.end(); ++it)
		{
			entry = &(*it);
			xfer == entry->name;
			xfer == entry->id;
		}
	}
	else
	{
		AsciiString templateName;
		UnsignedShort id;
		xfer == tocCount;

		for (UnsignedInt i = 0; i < tocCount; ++i)
		{
			xfer == templateName;
			xfer == id;
			addTOCEntry(templateName, id);
		}
	}
}
