// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/iniexception /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include

// FILE: INIAudioEventInfo.cpp ////////////////////////////////////////////////
//
// The two field parsers the AudioEvent block table points at that are not
// INI:: statics: parseDelay at 0x000AFF40 and parsePitchShift at 0x000AFFF0,
// both file-scope in Zero Hour's INIAudioEventInfo.cpp and both named here by
// the string each pushes into its INIException.
//
// Retail keeps the DEBUG_ASSERTCRASH that Zero Hour writes: it throws
// INIException with the three-argument form, which is how the rest of this
// directory spells a failed INI check.
//
// AudioEventInfo's BFME layout is not otherwise known, so it is described here
// by the two offsets these bodies actually touch - m_audioName at +8 and the
// delay/pitch pair - rather than reconstructed whole.
//
///////////////////////////////////////////////////////////////////////////////

#include "Common/INIException.h"

#include "../../../Include/Common/ScalarTypes.h"


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	const char *getNextToken( const char *seps = 0 );
	static Int scanInt( const char *token );
	static Real scanReal( const char *token );

	static void parseAsciiString( INI *ini, void *instance, void *store, const void *userData );
	static void parsePercentToReal( INI *ini, void *instance, void *store, const void *userData );
	static void parseInt( INI *ini, void *instance, void *store, const void *userData );
	static void parseReal( INI *ini, void *instance, void *store, const void *userData );
	static void parseIndexList( INI *ini, void *instance, void *store, const void *userData );
	static void parseBitString32( INI *ini, void *instance, void *store, const void *userData );
	static void parseSoundsList( INI *ini, void *instance, void *store, const void *userData );
};

struct BfmeAudioEventInfo
{
	char m_pad0[8];
	char *m_audioName;          // +0x08, a StringBase-backed AsciiString
	char m_pad1[0x10];
	Real m_pitchShiftMin;       // +0x1C
	Real m_pitchShiftMax;       // +0x20
	char m_pad2[4];
	Int m_delayMin;             // +0x28
	Int m_delayMax;             // +0x2C
};

// AsciiString::str() inlined: the characters sit past the eight-byte
// StringBase header, and an empty string reads as the shared "".
static const char *bfmeStr( const char *text )
{
	return text ? text + 8 : "";
}

// ?parseDelay@@YAXPAVINI@@PAX0PBX@Z
void parseDelay( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	BfmeAudioEventInfo *attribs = (BfmeAudioEventInfo *)store;

	Int min = INI::scanInt( ini->getNextToken() );
	Int max = INI::scanInt( ini->getNextToken() );

	if( min < 0 || min > max )
		throw INIException( 3, "Bad delay values for audio event %s", bfmeStr( attribs->m_audioName ) );

	attribs->m_delayMin = min;
	attribs->m_delayMax = max;
}

// ?parsePitchShift@@YAXPAVINI@@PAX1PBX@Z
void parsePitchShift( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	BfmeAudioEventInfo *attribs = (BfmeAudioEventInfo *)store;

	Real min = INI::scanReal( ini->getNextToken() );
	Real max = INI::scanReal( ini->getNextToken() );

	if( !(min < -100) && !(min > max) )
	{
		attribs->m_pitchShiftMin = 1.0f + min/100;
		attribs->m_pitchShiftMax = 1.0f + max/100;
		return;
	}

	throw INIException( 3, "Bad pitch shift values for audio event %s", bfmeStr( attribs->m_audioName ) );
}

// The word lists the table below hands to its parsers. The first three carry
// Zero Hour's names (INIAudioEventInfo.cpp); BFME changed their entries, which
// are read from retail at 0x012A821C, 0x012A8234 and 0x012A8264.
char *theAudioPriorityNames[] =
{
	"LOWEST",
	"LOW",
	"NORMAL",
	"HIGH",
	"CRITICAL",
	0
};

char *theSoundTypeNames[] =
{
	"UI",
	"WORLD",
	"SHROUDED",
	"GLOBAL",
	"VOICE",
	"PLAYER",
	"ALLIES",
	"ENEMIES",
	"EVERYONE",
	"FAKE",
	"DEFAULT",
	0
};

char *theAudioControlNames[] =
{
	"LOOP",
	"RANDOM",
	"RANDOMSTART",
	"INTERRUPT",
	"FADE_ON_KILL",
	"FADE_ON_START",
	0
};

// New in BFME, so its original name is unknown. parseVolumeSliderMultiplier
// reads it too.
extern const char *const g_Va012A8280[] =
{
	"SOUNDFX",
	"VOICE",
	"MUSIC",
	"AMBIENT",
	"MOVIE",
	"NONE",
	0
};

// Where parseSoundsList adds up the weights of the Sounds, Attack and Decay
// lists: offsets into AudioEventInfo, passed as the entry's user data.
extern const Int g_Va010813E8 = 0x4C;
extern const Int g_Va010813EC = 0x5C;
extern const Int g_Va010813F0 = 0x6C;

typedef void (*INIFieldParseProc)( INI *ini, void *instance, void *store, const void *userData );

struct FieldParse
{
	const char *token;
	INIFieldParseProc parse;
	const void *userData;
	Int offset;
};

class AudioEventInfo
{
public:
	static const FieldParse m_audioEventInfo[];

private:
	static void parseVolumeSliderMultiplier( INI *ini, void *instance, void *store, const void *userData );
};

// The parse table for the audio event blocks, retail 0x010813F8.
const FieldParse AudioEventInfo::m_audioEventInfo[] =
{
	{ "Filename",               INI::parseAsciiString,       0,                     0x0C },
	{ "Volume",                 INI::parsePercentToReal,     0,                     0x10 },
	{ "VolumeShift",            INI::parsePercentToReal,     0,                     0x14 },
	{ "MinVolume",              INI::parsePercentToReal,     0,                     0x18 },
	{ "PitchShift",             parsePitchShift,             0,                     0 },
	{ "PlayPercent",            INI::parsePercentToReal,     0,                     0x24 },
	{ "Delay",                  parseDelay,                  0,                     0 },
	{ "Limit",                  INI::parseInt,               0,                     0x30 },
	{ "Priority",               INI::parseIndexList,         theAudioPriorityNames, 0x34 },
	{ "Type",                   INI::parseBitString32,       theSoundTypeNames,     0x38 },
	{ "Control",                INI::parseBitString32,       theAudioControlNames,  0x3C },
	{ "Sounds",                 INI::parseSoundsList,        &g_Va010813E8,         0x40 },
	{ "Attack",                 INI::parseSoundsList,        &g_Va010813EC,         0x50 },
	{ "Decay",                  INI::parseSoundsList,        &g_Va010813F0,         0x60 },
	{ "MinRange",               INI::parseReal,              0,                     0x74 },
	{ "MaxRange",               INI::parseReal,              0,                     0x78 },
	{ "LowPassCutoff",          INI::parsePercentToReal,     0,                     0x70 },
	{ "ReverbEffectLevel",      INI::parsePercentToReal,     0,                     0x7C },
	{ "DryLevel",               INI::parsePercentToReal,     0,                     0x80 },
	{ "SubmixSlider",           INI::parseIndexList,         g_Va012A8280,          0x88 },
	{ "VolumeSliderMultiplier", parseVolumeSliderMultiplier, 0,                     0x8C },
	{ 0,                        0,                           0,                     0 }
};
