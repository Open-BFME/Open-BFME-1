// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME7: Zero Hour's CommandSet::parseCommandButton (retail 0x0049C7C0
// 207 B) as a standalone TU.  The token names a command button looked up
// through TheControlBar (VA 0x012F33F8) with a temporary AsciiString; an
// unknown name throws INIException(3 "Unknown command '%s' found in command
// set. File: %s Line: %d\n") -- BFME's INI::getFilename returns the name BY
// VALUE (hidden-pointer call into a stack temporary whose inline str() is
// read) and getLineNum is the 16-byte accessor at 0x00850810.  The button is
// stored at the userData index of the store array.

#include "../../../../Include/Common/ScalarTypes.h"



#include "ascii_string.h"

class INIException
{
public:
	INIException( Int code, const char *msg, ... );
	INIException( const INIException &other );
	~INIException();

private:
	Int m_code;
	const char *m_msg;
};

class INI
{
public:
	const char *getNextToken( const char *seps = 0 );
	AsciiString getFilename( void ) const;
	Int getLineNum( void ) const;
};

class CommandButton;

class ControlBar
{
public:
	const CommandButton *findCommandButton( const AsciiString &name );
};

extern ControlBar *TheControlBar;

typedef void (*INIFieldParseProc)( INI *ini, void *instance, void *store, const void *userData );

struct FieldParse
{
	const char *token;
	INIFieldParseProc parse;
	const void *userData;
	Int offset;
};

class CommandSet
{
public:
	static void parseCommandButton( INI *ini, void *instance, void *store, const void *userData );
	static const FieldParse m_commandSetFieldParseTable[];
};

// Retail VA 0x010FB5E0, read by INI::parseCommandSetDefinition (0x004A2150).
// BFME has twenty button slots, Zero Hour eighteen. m_command is at +0x10.
const FieldParse CommandSet::m_commandSetFieldParseTable[] =
{
	{ "1",	CommandSet::parseCommandButton, (const void *)0,	0x10 },
	{ "2",	CommandSet::parseCommandButton, (const void *)1,	0x10 },
	{ "3",	CommandSet::parseCommandButton, (const void *)2,	0x10 },
	{ "4",	CommandSet::parseCommandButton, (const void *)3,	0x10 },
	{ "5",	CommandSet::parseCommandButton, (const void *)4,	0x10 },
	{ "6",	CommandSet::parseCommandButton, (const void *)5,	0x10 },
	{ "7",	CommandSet::parseCommandButton, (const void *)6,	0x10 },
	{ "8",	CommandSet::parseCommandButton, (const void *)7,	0x10 },
	{ "9",	CommandSet::parseCommandButton, (const void *)8,	0x10 },
	{ "10",	CommandSet::parseCommandButton, (const void *)9,	0x10 },
	{ "11",	CommandSet::parseCommandButton, (const void *)10,	0x10 },
	{ "12",	CommandSet::parseCommandButton, (const void *)11,	0x10 },
	{ "13",	CommandSet::parseCommandButton, (const void *)12,	0x10 },
	{ "14",	CommandSet::parseCommandButton, (const void *)13,	0x10 },
	{ "15",	CommandSet::parseCommandButton, (const void *)14,	0x10 },
	{ "16",	CommandSet::parseCommandButton, (const void *)15,	0x10 },
	{ "17",	CommandSet::parseCommandButton, (const void *)16,	0x10 },
	{ "18",	CommandSet::parseCommandButton, (const void *)17,	0x10 },
	{ "19",	CommandSet::parseCommandButton, (const void *)18,	0x10 },
	{ "20",	CommandSet::parseCommandButton, (const void *)19,	0x10 },
	{ 0, 0, 0, 0 }
};

// ?parseCommandButton@CommandSet@@SAXPAVINI@@PAX1PBX@Z
void CommandSet::parseCommandButton( INI *ini, void *, void *store, const void *userData )
{
	const char *token = ini->getNextToken();
	const CommandButton *commandButton;
	{
		AsciiString name( token );
		commandButton = TheControlBar->findCommandButton( name );
	}
	if( commandButton == 0 )
	{
		throw INIException( 3, "Unknown command '%s' found in command set. File: %s Line: %d\n",
			token, ini->getFilename().str(), ini->getLineNum() );
	}
	const CommandButton **buttonArray = (const CommandButton **)store;
	buttonArray[ (Int)userData ] = commandButton;
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?getLineNum@INI@@QBEHXZ=?bfmeGoBCF@BfmeThingBCF@@QAEXXZ")
