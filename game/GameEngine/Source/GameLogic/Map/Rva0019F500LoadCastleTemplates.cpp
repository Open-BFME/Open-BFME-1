// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringbaseascii /Iinputs/reference/shims/buildlistinfo /Iinputs/reference/shims/moduledata /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x0019F500 (725 bytes, ending on the throw tail's call): clears the
// castle templates, then loads Bases\<name>\<name>.bse for every name in the
// list at +0x0c.  Each file's "CastleTemplates" chunk goes to the reader behind
// ILT 0x0001F384.  An empty name ends the load, a missing file is skipped and a
// corrupt one throws.
//
// The body has the control flow of SidesList::parseCastleTemplateMaps in
// open-bfme-2 (0x0032F84F there).  GameLogic::init calls it through ILT
// 0x000456BA on g_bfmeTableERJ, the SidesList singleton, and that matched
// caller's address-based name is kept.
#define _STLP_NO_EXCEPTIONS 1
#include "PreRTS.h"
#include "Common/Dict.h"
#include "Common/Errors.h"
#include <list>

// Retail releases the temporary strings through StringBase<char> at 0x00887940.
inline AsciiString::~AsciiString()
{
	reinterpret_cast<StringBase<char> *>(this)->releaseBuffer();
}
class BfmeParserRegistryVE;
class Q1Forwardee0000871A;

class UserParser {
};

struct DataChunkInfo;

class ChunkInputStream {
public:
  virtual int read(char *data, int size) = 0;
  virtual int tell() = 0;
};

class DataChunkTableOfContents {
public:
  DataChunkTableOfContents();
  ~DataChunkTableOfContents();
  void read(ChunkInputStream &stream);

private:
  void *m_list;
  int m_listLength;
  unsigned int m_nextID;
  bool m_headerOpened;
};

class CachedFileInputStream : public ChunkInputStream {
public:
  CachedFileInputStream();
  ~CachedFileInputStream();

  int read(char *data, int size);
  int tell();
  bool open(AsciiString path);
  void close();

private:
  unsigned char m_storage[12];
};

// The retail DataChunkInput is a 40-byte local.  Keep its storage explicit;
// its registry/drop base is passed as an address view at the call sites.
class DataChunkInput {
protected:
  ChunkInputStream *m_file;
  DataChunkTableOfContents m_contents;
  int m_fileposOfFirstChunk;
  void *m_parserList;
  void *m_chunkStack;
  void *m_currentObject;
  void *m_userData;

public:
  explicit DataChunkInput(ChunkInputStream *stream);
  ~DataChunkInput();

  bool parse(void *context);
  UserParser *registerParser(
      const AsciiString &name, const AsciiString &empty,
      bool (*callback)(DataChunkInput &, DataChunkInfo *, void *),
      void *context);

};

class BfmeParserRegistryVE {
};

class Q1Forwardee0000871A {
public:
  void handle(int token);
};

class BfmeTableERJ;
#pragma pointers_to_members(full_generality,multiple_inheritance)
typedef bool (BfmeTableERJ::*Callback0019F500)(DataChunkInput&,DataChunkInfo*);

// The binding stores an eight-byte member pointer: entry, then adjustment.
static __forceinline Callback0019F500 callbackAt0019F500(unsigned address)
{
	union
	{
		Callback0019F500 method;
		struct
		{
			unsigned address;
			int adjustment;
		} words;
	} bits;
	bits.words.address = address;
	bits.words.adjustment = 0;
	return bits.method;
}

typedef bool (*CallbackBase0019F500)(DataChunkInput&,DataChunkInfo*,void*);

// Retail vtables: base 0x0107C7D0 and binding 0x0109BFD4, as in
// CachedSidesLoader0019EC80.cpp.
// 0x0107C7D0, under the name of the class that emits the vtable.
extern "C" int __identifier("??_7BfmeParserBindingBaseVE@@6B@")[];
extern "C" int __identifier("??_7BfmeParserBindingVE@@6B@")[];
#define g_0109BFD4 __identifier("??_7BfmeParserBindingVE@@6B@")
extern "C" void __identifier("?bfmeAskCW@@YAEPAX0PAVBfmeTargetCW@@@Z")() throw(...);
// The parser callback is the ILT entry 0x0001579E (target 0x001028D0), which
// has its body under its thunk name.
static __forceinline void bfmeChunkParserVE()
{
    typedef void (__cdecl *Function)();
    reinterpret_cast<Function>(&__identifier("?bfmeAskCW@@YAEPAX0PAVBfmeTargetCW@@@Z"))();
}
extern "C" void __identifier("?read@BuildListsReader0019F1E0@@QAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z")();

class ParserBase0019F500
{
public:
	ParserBase0019F500(DataChunkInput *file, const AsciiString &label, const AsciiString &parent)
	{
		vtable_ = __identifier("??_7BfmeParserBindingBaseVE@@6B@");
		file_ = file;
		token_ = file->registerParser(label, parent, (CallbackBase0019F500)bfmeChunkParserVE, this);
	}
	~ParserBase0019F500()
	{
		vtable_ = __identifier("??_7BfmeParserBindingBaseVE@@6B@");
		((Q1Forwardee0000871A *)file_)->handle((int)token_);
	}

protected:
	void *vtable_;
	DataChunkInput *file_;
	UserParser *token_;
};

class ParserBinding0019F500 : public ParserBase0019F500
{
public:
	__forceinline ParserBinding0019F500(BfmeTableERJ *owner, Callback0019F500 cb, DataChunkInput *file, const AsciiString &label)
		: ParserBase0019F500(file, label, AsciiString::TheEmptyString)
	{
		vtable_ = g_0109BFD4;
		owner_ = owner;
		callback_ = cb;
	}

private:
	BfmeTableERJ *owner_;
	Callback0019F500 callback_;
};

extern "C" unsigned int __cdecl strlen(const char *);
#pragma intrinsic(strlen)
template<> inline void StringBase<char>::concat(const char *s) { concat(s, strlen(s)); }
template<> inline bool StringBase<char>::isEmpty() const { return !m_data || !m_data->length; }
template<> inline void StringBase<char>::concat(const StringBase<char> &s)
{
	const int n = s.m_data ? s.m_data->length : 0;
	const char *p = s.m_data ? s.m_data->data : "";
	concat(p, n);
}

class Rva0019E800Owner
{
public:
	void clear();
};

class BfmeTableERJ
{
public:
	void rva0019F500();

private:
	char m_unreconstructed00[0x0c];
	_STL::list<AsciiString> m_castleTemplateMaps;	// +0x0c
};

void BfmeTableERJ::rva0019F500()
{
	((Rva0019E800Owner *)this)->clear();

	for (_STL::list<AsciiString>::iterator it = m_castleTemplateMaps.begin(); it != m_castleTemplateMaps.end(); ++it)
	{
		// The named reference matters: it moves the compiler's rotation of
		// scratch registers, and so the register that carries &path into the
		// copy of fileName below.
		const AsciiString &mapName = *it;
		AsciiString name(mapName);
		if (name.isEmpty())
			return;

		AsciiString path("Bases\\");
		((StringBase<char> &)path).concat((const StringBase<char> &)name);
		((StringBase<char> &)path).concat("\\", 1);
		((StringBase<char> &)path).concat((const StringBase<char> &)name);
		((StringBase<char> &)path).concat(".bse", 4);
		AsciiString fileName(path);

		CachedFileInputStream file;
		if (!file.open(fileName))
			continue;

		DataChunkInput input(&file);
		ParserBinding0019F500 parser(this, callbackAt0019F500((unsigned)__identifier("?read@BuildListsReader0019F1E0@@QAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z")), &input, AsciiString("CastleTemplates"));
		if (!input.parse(0))
			throw ERROR_CORRUPT_FILE_FORMAT;
		file.close();
	}
}
