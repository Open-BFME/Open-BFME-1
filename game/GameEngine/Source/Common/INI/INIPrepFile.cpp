// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/iniexception
// stlport
// INI::prepFile, retail 0x00853610 (1037 bytes).
//
// Zero Hour's prepFile only opens the file and saves its name and load type.
// BFME reads the whole file into the line table at +0x834, closes it again,
// and runs a macro pass over the lines: every "#define NAME value" line is
// blanked and its value goes into the macro table at VA 0x0130CE58 under the
// hash of NAME, where INI::preprocessMacro (0x008524B0) looks it up. Macros
// are refused in map.ini, with a lower-case letter in the name, without a
// value, and when the name (its hash) is already taken.
//
// The 'a' < c < 'z' test is retail's own: a name whose only lower-case letters
// are 'a' and 'z' passes it.

#include <hash_map>
#include <vector>
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
#include "Common/INIException.h"

// Inlined here by retail.
template<> inline bool StringBase<char>::isEmpty() const { return m_data == 0 || m_data->length == 0; }

typedef int Int;
typedef unsigned int UnsignedInt;

enum INILoadType
{
	INI_LOAD_INVALID,
	INI_LOAD_OVERWRITE,
	INI_LOAD_CREATE_OVERRIDES,
	INI_LOAD_MULTIFILE
};

class File
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void close();
};

class FileSystem
{
public:
	File *openFile(const char *filename, int access);
};

extern FileSystem *TheFileSystem;

struct INILine
{
	const char *m_text;
	Int m_unknown4;
};

class INILineBuffer
{
public:
	const char *getText(Int index) const;

	void *m_unknown0;
	void *m_unknown4;
	_STL::vector<INILine> m_lines;
};

// The tokenizer body 0x009CC020 is rowed under this owner.
class BfmeOwnVTU
{
public:
	bool bfmeApplyVTU(File *file);
};

// What the make_pair body 0x008521D0 returns by value: the hash and the text.
struct BfmeOutDQB
{
	int m_bfmeA;
	AsciiString m_bfmeSub;
};

BfmeOutDQB *bfmeGoDQB(BfmeOutDQB *out, int *src, void *arg);
typedef BfmeOutDQB (__cdecl *MakeMacroProc)(const UnsignedInt &hash, const AsciiString &text);

// The value type of the macro table, pair<const UnsignedInt, AsciiString>.
struct BfmeHashValue
{
	BfmeHashValue(const BfmeOutDQB &made) : m_bfmeKey(made.m_bfmeA), m_bfmeSecond(made.m_bfmeSub) {}

	UnsignedInt m_bfmeKey;
	AsciiString m_bfmeSecond;
};

struct BfmeHashNode;
class Gen_00852760;

struct BfmeInsertResultF
{
	BfmeHashNode *m_bfmeNode;
	Gen_00852760 *m_bfmeTable;
	bool m_bfmeInserted;
};

class Gen_00852760
{
public:
	BfmeInsertResultF bfmeInsertUnique(const BfmeHashValue *value);
};

// The table type RvaHashResize.cpp spells for the resize body 0x00852340.
struct Rva00852340Value
{
	UnsignedInt m_key;
	void *m_text;
};

struct Rva00852340ExtractKey
{
	const UnsignedInt &operator()(const Rva00852340Value &x) const { return x.m_key; }
};

typedef _STL::hashtable<Rva00852340Value, UnsignedInt, _STL::hash<UnsignedInt>,
	Rva00852340ExtractKey, _STL::equal_to<UnsignedInt>,
	_STL::allocator<Rva00852340Value> > Rva00852340Table;

// STLport's hash_map, with insert as hashtable::insert_unique spells it: grow
// for one more element, then insert without resizing.
struct INIMacroHash
{
	char m_functors[4];
	void *m_buckets[3];
	UnsignedInt m_count;

	BfmeInsertResultF insert(const BfmeHashValue &value)
	{
		((Rva00852340Table *)this)->resize(m_count + 1);
		return ((Gen_00852760 *)this)->bfmeInsertUnique(&value);
	}
};

// Rva00C6DB80StaticInit.cpp owns the table; it is recorded under this name.
extern "C" char __identifier("?TheBfmeObject_00C70E60@@3VGen_00C70E60Target@@A");
#define TheINIMacroHash (reinterpret_cast<INIMacroHash &>(__identifier("?TheBfmeObject_00C70E60@@3VGen_00C70E60Target@@A")))

// The hash INI::preprocessMacro takes over a token.
static inline UnsignedInt hashMacroName(const char *text)
{
	UnsignedInt hash = 0;
	UnsignedInt shift = 0;
	if (*text != 0)
	{
		const char *p = text;
		do
		{
			shift = (*p + shift) & 0x1f;
			hash ^= (1u << shift);
			++p;
		} while (*p != 0);
	}
	return hash;
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
protected:
	void prepFile(AsciiString filename, INILoadType loadType);

	File *m_file;
	AsciiString m_filename;
	INILoadType m_loadType;
	char m_padding[0x828];
	INILineBuffer m_lines; // +0x834
};

void INI::prepFile(AsciiString filename, INILoadType loadType)
{
	// if we have a file open already -- we can't do another one
	if (m_file != 0)
	{
		throw INIException(6, "INI::load, cannot open file '%s', file already open\n",
			filename.str());
	}

	// open the file
	m_file = TheFileSystem->openFile(filename.str(), 1);
	if (m_file == 0)
	{
		throw INIException(7, "INI::load, cannot open file '%s'\n",
			filename.str());
	}

	// read all of its lines, then let go of it
	((BfmeOwnVTU *)&m_lines)->bfmeApplyVTU(m_file);
	m_file->close();
	m_file = 0;

	Int lineIndex = 0;
	for (; lineIndex < (Int)m_lines.m_lines.size(); lineIndex++)
	{
		const char *rawLine = m_lines.getText(lineIndex);
		AsciiString line(rawLine);

		if (static_cast<const StringBase<char> &>(line).startsWith("#define", 7))
		{
			// the block parser must not see this line
			*(char *)rawLine = 0;

			// "#define" itself, reused for the value below
			AsciiString value;
			line.nextToken(&value);
			AsciiString name;
			line.nextToken(&name);

			if (static_cast<const StringBase<char> &>(filename).endsWith("map.ini", 7))
			{
				throw INIException(8,
					"%s:\nMACROs not allowed in map.ini.\n%s.",
					filename.str(), name.str());
			}

			const char *nameText = name.str();
			while (*nameText != 0)
			{
				if (*nameText > 'a' && *nameText < 'z')
				{
					throw INIException(8,
						"%s:\nMACRO names must use UPPERCASE letters.\n%s.",
						filename.str(), name.str());
				}
				++nameText;
			}

			line.nextToken(&value);
			if (value.isEmpty())
			{
				throw INIException(8,
					"%s:\nError parsing MACRO.\n%s has no value",
					filename.str(), name.str());
			}

			bool duplicate = !TheINIMacroHash.insert(
				((MakeMacroProc)&bfmeGoDQB)(hashMacroName(name.str()), value)).m_bfmeInserted;
			if (duplicate)
			{
				throw INIException(8,
					"%s:\nDuplicate MACRO names.\n%s.",
					filename.str(), name.str());
			}
		}
	}

	// save our filename and load type
	m_filename = filename;
	m_loadType = loadType;
}
