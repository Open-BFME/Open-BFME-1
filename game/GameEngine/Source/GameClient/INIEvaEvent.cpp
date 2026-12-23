// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Eva::iniParseNewEvaEvent, retail 0x00426C60 (813 bytes): the block parser for
// a new Eva event. The name may not be "None" or a predefined event (id below
// 17). A map.ini adds a record, its name and a check to the live tables, or
// changes an event it added before. Eva.ini adds a record to its own table and
// may not define an event twice. Each new record starts as a copy of the
// default event. Its sibling for predefined events is INIPredefinedEvaEvent.cpp.
// Structure from Open-BFME-2 Eva.cpp (iniParseNewEvaEvent).

#define _STLP_NO_EXCEPTIONS 1
#include "ascii_string.h"
#include <hash_map>
#include <vector>

#include "../../Include/Common/ScalarTypes.h"

struct FieldParse;
extern "C" unsigned char bfmeStrEBJ[]; // Eva event field table, 0x010F1B68

enum
{
	INI_LOAD_CREATE_OVERRIDES = 2,
	PREDEFINED_EVA_EVENT_COUNT = 17
};

class INI
{
public:
	const char *getNextToken(const char *separators = 0);
	void initFromINI(void *object, const FieldParse *fieldParse);
	Int getLoadType() const { return *(const Int *)((const char *)this + 8); }
};

class INIException
{
public:
	INIException(Int code, const char *message, ...);
	INIException(const INIException &other);
	~INIException();

private:
	Int m_code;
	const char *m_message;
};

namespace rts
{
template <class T> struct hash;
template <> struct hash<AsciiString>
{
	UnsignedInt operator()(const AsciiString &value) const;
};

template <class T> struct equal_to;
template <> struct equal_to<AsciiString>
{
	Bool operator()(const AsciiString &left, const AsciiString &right) const;
};
} // namespace rts

// The name maps, spelled as in EvaConstructor.cpp: the matched resize and
// insert bodies carry this pointer payload, which holds the event's index.
struct Rva004240F0Value
{
	UnsignedInt m_payload;
};
typedef rts::hash<AsciiString> EvaNameHash;
typedef rts::equal_to<AsciiString> EvaNameEqual;
typedef _STL::pair<const AsciiString, Rva004240F0Value *> EvaNameIndexPair;
typedef _STL::hash_map<AsciiString, Rva004240F0Value *, EvaNameHash, EvaNameEqual> EvaNameIndexMap;

// View of the same map for the matched lookup at 0x004246F0.
class Rva004246F0Node
{
public:
	Rva004246F0Node *m_next;
	AsciiString m_key;
	Int m_message;
};

class Rva004246F0Table
{
public:
	Rva004246F0Node *find(const AsciiString &key) const;
};

struct EvaNameIterator
{
	EvaNameIterator(Rva004246F0Node *node, const Rva004246F0Table *table) : m_node(node), m_table(table) {}

	Rva004246F0Node *m_node;
	const Rva004246F0Table *m_table;
};

static inline Rva004246F0Node *findName(const EvaNameIndexMap &names, const AsciiString &name)
{
	const Rva004246F0Table *table = (const Rva004246F0Table *)&names;
	return EvaNameIterator(table->find(name), table).m_node;
}

// The side sounds of an event: a map around the tree that the matched
// assignment (0x00424AC0) and destructor (0x004247C0) work on.
class EvaMessageTail
{
public:
	EvaMessageTail &operator=(const EvaMessageTail &other);

private:
	char m_body[12];
};

struct EvaSideSoundsMap
{
	EvaMessageTail m_tree;
};

class BfmeEvaCheckInfoTail
{
public:
	~BfmeEvaCheckInfoTail();

private:
	char m_body[12];
};

// A default event record, as the matched constructor at 0x00425680 builds it.
class Rva00425680Object
{
public:
	Rva00425680Object();

private:
	Int m_unmodelled[4];
	BfmeEvaCheckInfoTail m_sideSounds;
};

// The same 28-byte record as the matched vector push_back (0x00426C00) names it.
struct Rva00426C00Element
{
	Int m_field00;
	Int m_field04;
	Int m_field08;
	Int m_field0C;
	EvaSideSoundsMap m_sideSounds; // +0x10
};

// The live check of an event, 24 bytes; a new one is invalid.
struct Gen_t_004258e0_p24cd
{
	Gen_t_004258e0_p24cd()
	{
		m_triggeredOnFrame = -1.0f;
		m_timeForNextCheck = -1.0f;
		m_alreadyPlayed = false;
	}

	Real m_triggeredOnFrame;
	Real m_timeForNextCheck;
	Real m_position[3];
	Bool m_alreadyPlayed;
};

typedef _STL::allocator<Rva00426C00Element> EvaRecordAllocator;
typedef _STL::allocator<Gen_t_004258e0_p24cd> EvaCheckAllocator;

namespace _STL
{
template <> class vector<Rva00426C00Element, EvaRecordAllocator>
{
public:
	void push_back(const Rva00426C00Element *value);
	Rva00426C00Element *begin() { return m_start; }
	Int size() const { return m_finish - m_start; }
	Rva00426C00Element &operator[](Int index) { return *(begin() + index); }

private:
	Rva00426C00Element *m_start;
	Rva00426C00Element *m_finish;
	Rva00426C00Element *m_endOfStorage;
};

template <> class vector<Gen_t_004258e0_p24cd, EvaCheckAllocator>
{
public:
	void push_back(const Gen_t_004258e0_p24cd &value);

private:
	Gen_t_004258e0_p24cd *m_start;
	Gen_t_004258e0_p24cd *m_finish;
	Gen_t_004258e0_p24cd *m_endOfStorage;
};
} // namespace _STL

typedef _STL::vector<Rva00426C00Element, EvaRecordAllocator> EvaRecordVector;
typedef _STL::vector<Gen_t_004258e0_p24cd, EvaCheckAllocator> EvaCheckVector;

class Eva
{
public:
	static void iniParseNewEvaEvent(INI *ini);

private:
	Int findEvent(const AsciiString &name)
	{
		const Rva004246F0Node *node = findName(m_eventNames, name);
		return node ? node->m_message : -1;
	}

	char m_unmodelled000[0x0C];
	EvaRecordVector m_allEvents;     // +0x0C
	EvaRecordVector m_iniEvents;     // +0x18
	EvaNameIndexMap m_eventNames;    // +0x24
	EvaNameIndexMap m_iniEventNames; // +0x38
	EvaCheckVector m_checks;         // +0x4C
};
extern Eva *TheEva;

void Eva::iniParseNewEvaEvent(INI *ini)
{
	AsciiString name(ini->getNextToken());
	if (name.compareNoCase("None") == 0)
		throw INIException(3, "Cannot use 'None' as a new Eva event's name");

	Rva00426C00Element *info;
	if (ini->getLoadType() == INI_LOAD_CREATE_OVERRIDES)
	{
		Int id = TheEva->findEvent(name);
		if (id == -1)
		{
			id = TheEva->m_allEvents.size();
			TheEva->m_allEvents.push_back((const Rva00426C00Element *)&Rva00425680Object());
			info = &TheEva->m_allEvents[id];
			EvaNameIndexPair entry(name, (Rva004240F0Value *)id);
			TheEva->m_eventNames.insert(entry);
			TheEva->m_checks.push_back(Gen_t_004258e0_p24cd());
		}
		else
		{
			if (id < PREDEFINED_EVA_EVENT_COUNT)
				throw INIException(
				    3, "'%s' is a predefined Eva event name, and cannot be used as a new event name",
				    name.str());
			info = &TheEva->m_allEvents[id];
		}
	}
	else
	{
		const Rva004246F0Node *node = findName(TheEva->m_iniEventNames, name);
		if (node)
		{
			if (node->m_message < PREDEFINED_EVA_EVENT_COUNT)
				throw INIException(
				    3, "'%s' is a predefined Eva event name, and cannot be used as a new event name",
				    name.str());
			throw INIException(3, "Cannot redefine existing Eva event '%s' in Eva.ini", name.str());
		}
		Int id = TheEva->m_iniEvents.size();
		TheEva->m_iniEvents.push_back((const Rva00426C00Element *)&Rva00425680Object());
		info = &TheEva->m_iniEvents[id];
		EvaNameIndexPair entry(name, (Rva004240F0Value *)id);
		TheEva->m_iniEventNames.insert(entry);
	}

	*info = TheEva->m_iniEvents[0];
	ini->initFromINI(info, (const FieldParse *)bfmeStrEBJ);
}
