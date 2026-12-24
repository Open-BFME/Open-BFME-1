// cl: /DNDEBUG /DWIN32 /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Retail 0x00139B40, 350 bytes: ThingFactory::newTemplate. The body follows the
// Zero Hour source with BFME's changes: the "DefaultThingTemplate" test goes
// through the ***TESTING predicate (also emitted out of line at 0x00137E20 and
// inlined here), the copy is bracketed by the global override copy flag, and
// addTemplate is inlined, which leaves its duplicate-name lookup as a bare call.
// The name table's find() returns an iterator that is compared with end(), as
// the STLport hash_map does. A pointer result compared with null gives the first
// temporary a stack slot of its own, which retail does not have.
#include "ascii_string.h"

// Retail IAT RVA 0x00F594BC is MSVCR71 strncmp (case-sensitive).
extern "C" __declspec(dllimport) int __cdecl strncmp(
	const char *, const char *, unsigned int);

typedef unsigned short UnsignedShort;

class ThingTemplate
{
public:
	ThingTemplate();
	ThingTemplate &operator=(const ThingTemplate &other);
	void setCopiedFromDefault();

	unsigned char m_prefix[0x20];
	AsciiString m_nameString;	// +0x20
	unsigned char m_middle[0x38C - 0x24];
	ThingTemplate *m_nextTemplate;	// +0x38C
	unsigned char m_beforeID[0x478 - 0x390];
	UnsignedShort m_templateID;	// +0x478
	unsigned char m_tail[0x4D4 - 0x47A];
};
typedef char VerifyThingTemplateSize[sizeof(ThingTemplate) == 0x4D4 ? 1 : -1];

// Set by the retail copy paths (0x00139A80 and this body) around the
// ThingTemplate copy assignment; defined in ThingFactory_newOverride.cpp.
extern bool TheBfmeOverrideCopyInProgress;

// The factory's name table, reached through the pins at ILT 0x0001460A (find)
// and 0x00027147 (operator[]).
struct Rva001366A0Node
{
	void *next;
	AsciiString key;
	ThingTemplate *value;
};
class Rva00137E80Map
{
public:
	Rva001366A0Node *find(const AsciiString &);
	ThingTemplate *&operator[](const AsciiString &);
};

class ThingTemplateHashMap
{
public:
	struct iterator
	{
		iterator(Rva001366A0Node *node, const ThingTemplateHashMap *table) : m_node(node), m_table(table) {}
		bool operator!=(const iterator &other) const { return m_node != other.m_node; }

		Rva001366A0Node *m_node;
		const ThingTemplateHashMap *m_table;
	};

	iterator find(const AsciiString &key) { return iterator(m_table.find(key), this); }
	iterator end() { return iterator(0, this); }
	ThingTemplate *&operator[](const AsciiString &key) { return m_table[key]; }

private:
	Rva00137E80Map m_table;
};

// Existing retail lookup owner at 0x00137E80.
class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

class ThingFactory
{
public:
	ThingTemplate *newTemplate(const AsciiString &name);

private:
	// NDEBUG compiles the duplicate-name DEBUG_CRASH out; the lookup remains.
	void addTemplate(ThingTemplate *tmplate)
	{
		m_templateHashMap.find(tmplate->m_nameString);
		tmplate->m_nextTemplate = m_firstTemplate;
		m_firstTemplate = tmplate;
		m_templateHashMap[tmplate->m_nameString] = tmplate;
	}

	bool exists(const AsciiString &name)
	{
		if (!strncmp(name.str(), "***TESTING", 10))
			return true;
		return m_templateHashMap.find(name) != m_templateHashMap.end();
	}

	unsigned char m_prefix[8];
	ThingTemplate *m_firstTemplate;	// +0x08
	UnsignedShort m_nextTemplateID;	// +0x0C
	unsigned char m_pad0e[2];
	ThingTemplateHashMap m_templateHashMap;	// +0x10
};

// ?newTemplate@ThingFactory@@QAEPAVThingTemplate@@ABVAsciiString@@@Z
ThingTemplate *ThingFactory::newTemplate(const AsciiString &name)
{
	ThingTemplate *newTemplate = new ThingTemplate;

	// if the default template is present, get it and copy over any data to
	// the new template
	if (exists(AsciiString("DefaultThingTemplate")))
	{
		const ThingTemplate *defaultT =
			reinterpret_cast<BfmeThingFactory *>(this)->findTemplate(AsciiString("DefaultThingTemplate"));

		// copy over static data
		TheBfmeOverrideCopyInProgress = true;
		*newTemplate = *defaultT;
		TheBfmeOverrideCopyInProgress = false;
		newTemplate->setCopiedFromDefault();
	}

	// give template a unique identifier
	UnsignedShort id = m_nextTemplateID;
	m_nextTemplateID = id + 1;
	newTemplate->m_templateID = id;

	// assign name
	newTemplate->m_nameString = name;

	// add to list
	addTemplate(newTemplate);

	// return the newly created template
	return newTemplate;
}
