// cl: /DNDEBUG /DWIN32 /MD /EHsc /O2 /Ob1 /Igame/Libraries/Source/WWVegas/WWLib
// BFME's script-engine listener watches the generic script names owned by the
// current TeamPrototype.  The TeamPrototype and string views are local to this
// TU so their BFME-only offsets do not alter the shared headers.

#include "../../../Include/Common/ScalarTypes.h"


extern const char g_bfmeEmptyAscii[];

template <typename T>
struct StringHeader
{
	int ref_count;
	unsigned short length;
	unsigned short capacity;
	T data[1];
};

#include "../../../../Libraries/Source/string/StringBase.h"

// This unit's string view emits inline copies that differ from the retail
// bodies; rename them so only retail-equal copies carry the names in the link.
#define getLength getLength_LocalView
class AsciiString : private StringBase<char>
{
public:
	AsciiString(const AsciiString &other) : StringBase<char>(other) {}
	~AsciiString() {}

	const char *str() const
	{
		return m_data ? m_data->data : g_bfmeEmptyAscii;
	}
	Int getLength() const { return m_data ? m_data->length : 0; }
	using StringBase<char>::concat;	// 0x00887D60
	Int compare(const AsciiString &other) const;
};

class UnicodeString : private StringBase<char>
{
public:
	__forceinline void release_LocalView() { releaseBuffer(); }
};

// The local temporary, under its own name: an emitted ??1UnicodeString would
// compete with retail's 0x0005EEA0.
class ScriptNameTemp_LocalView
{
public:
	ScriptNameTemp_LocalView() : m_data(0) {}
	~ScriptNameTemp_LocalView() { text().release_LocalView(); }
	UnicodeString &text() { return *(UnicodeString *)this; }

private:
	void *m_data;
};

class Script;
class BfmeEnableListener;

class TeamPrototype
{
public:
	Script *getGenericScript(Int scriptToRetrieve, UnicodeString *outName);

private:
	friend class BfmeEnableListener;
	char m_pad[0x1F0];
	AsciiString m_teamGenericScripts[32];
};

class BfmeEnableListener
{
public:
	// ?notify@BfmeEnableListener@@QAE_NABVAsciiString@@0_N@Z
	Bool notify(const AsciiString &name, const AsciiString &canonical,
		Bool enabled);

private:
	char m_pad04[4];
	TeamPrototype *m_teamPrototype;
	char m_pad08[0x3C];
	unsigned char m_enabled[32];
};

// ?notify@BfmeEnableListener@@QAE_NABVAsciiString@@0_N@Z
Bool BfmeEnableListener::notify(const AsciiString &name,
	const AsciiString &canonical, Bool enabled)
{
	if (m_teamPrototype == 0)
		return false;
	if (m_teamPrototype->getGenericScript(0, 0) == 0)
		return false;

	{
		Bool changed = false;
		AsciiString canonicalName(canonical);
		__declspec(align(4)) char slash = '/';
		canonicalName.concat(&slash, 1);
		canonicalName.concat(name.str(), name.getLength());

		for (Int i = 0; i < 32; ++i)
		{
			AsciiString *genericScript =
				&m_teamPrototype->m_teamGenericScripts[i];
			ScriptNameTemp_LocalView scriptName;
			Script *script = m_teamPrototype->getGenericScript(i, &scriptName.text());
			Bool matchesName = false;
			if (script != 0)
			{
				if (canonical.compare((const AsciiString &)scriptName) == 0)
				{
					if (genericScript->compare(name) == 0)
						matchesName = true;
					if (genericScript->compare(canonicalName) == 0 || matchesName)
					{
						m_enabled[i] = enabled;
						changed = true;
					}
				}
			}
		}
		return changed;
	}
}
