// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /D_STLP_NO_EXCEPTIONS
// stlport

#include <map>

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"


namespace _STL
{
template <> struct less<AsciiString>
{
	bool operator()(const AsciiString &left, const AsciiString &right) const
	{
		return left.compare(right) < 0;
	}
};
}

class INI
{
public:
	const char *getNextToken(const char *seps = 0);
};

extern "C" void __identifier("??0AudioEventRTS@@QAE@ABVAsciiString@@H@Z")() throw(...);
extern "C" void __identifier("?bfmeSetNameTQ@AudioEventTQ@@QAEXVBfmeStrTQ@@@Z")() throw(...);
extern "C" void __identifier("??1AudioEventRTS@@UAE@XZ")() throw(...);
extern "C" void __identifier("??0AudioEventRTS@@QAE@ABV0@@Z")() throw(...);
extern "C" void __identifier("?rva0013f8b0@@YA?AURva0013F8B0Pair@@ABVAsciiString@@ABVAudioEventRTS@@@Z")() throw(...);

struct Rva00142DF0Value
{
	Rva00142DF0Value(const AsciiString &name, int extra)
	{
		typedef void (Rva00142DF0Value::*Call)(const AsciiString &, int);
		union { void *address; Call member; } call;
		call.address = (void *)&__identifier("??0AudioEventRTS@@QAE@ABVAsciiString@@H@Z");
		(this->*call.member)(name, extra);
	}

	Rva00142DF0Value(const Rva00142DF0Value &right)
	{
		typedef void (Rva00142DF0Value::*Call)(const Rva00142DF0Value &);
		union { void *address; Call member; } call;
		call.address = (void *)&__identifier("??0AudioEventRTS@@QAE@ABV0@@Z");
		(this->*call.member)(right);
	}

	~Rva00142DF0Value()
	{
		typedef void (Rva00142DF0Value::*Call)();
		union { void *address; Call member; } call;
		call.address = (void *)&__identifier("??1AudioEventRTS@@UAE@XZ");
		(this->*call.member)();
	}

	void setEventName(AsciiString name)
	{
		typedef void (Rva00142DF0Value::*Call)(AsciiString);
		union { void *address; Call member; } call;
		call.address = (void *)&__identifier("?bfmeSetNameTQ@AudioEventTQ@@QAEXVBfmeStrTQ@@@Z");
		(this->*call.member)(name);
	}

	unsigned char m_storage[0x70];
};

typedef std::map<AsciiString, Rva00142DF0Value> PerUnitSoundMap;
typedef std::pair<AsciiString, Rva00142DF0Value> Rva0013F8B0Pair;
typedef Rva0013F8B0Pair (__cdecl *Rva0013F8B0Call)(
	const AsciiString &, const Rva00142DF0Value &);

// ?parseArbitrarySoundsIntoMap@@YAXPAVINI@@PAX1PBX@Z
void parseArbitrarySoundsIntoMap(INI *ini, void *instance, void *, const void *userData)
{
	PerUnitSoundMap *mapSounds = (PerUnitSoundMap *)instance;
	const char *name = (const char *)userData;
	const char *token = ini->getNextToken();
	Rva00142DF0Value a(AsciiString::TheEmptyString, 0);
	if (token)
	{
		typedef void (Rva00142DF0Value::*Call)(AsciiString);
		union { void *address; Call member; } setName;
		setName.address = (void *)&__identifier("?bfmeSetNameTQ@AudioEventTQ@@QAEXVBfmeStrTQ@@@Z");
		(a.*setName.member)(token);
	}
	union { void *address; Rva0013F8B0Call function; } call;
	call.address = (void *)&__identifier("?rva0013f8b0@@YA?AURva0013F8B0Pair@@ABVAsciiString@@ABVAudioEventRTS@@@Z");
	mapSounds->insert(call.function(AsciiString(name), a));
}
