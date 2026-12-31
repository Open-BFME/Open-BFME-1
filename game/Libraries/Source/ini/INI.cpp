// cl: /DNDEBUG /DWIN32 /D_WINDOWS /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/iniexception
// stlport
// INI, retail block 0x00850600..0x008541D6. EA's path for this unit is
// Libraries/Source/ini/INI.cpp (WorldBuilder). It reads a whole file through TextFile,
// expands the file's #define macros, and hands each block and field to its parser.

#include <hash_map>
#include <set>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "ascii_string.h"
#include "Common/INIException.h"
#include "../file/TextFile.h"
#include "../../Include/Lib/Coord2D.h"
#include "../../Include/Lib/Coord3D.h"
#include "../../Include/Lib/ICoord2D.h"

typedef int Int;
typedef unsigned int UnsignedInt;
typedef float Real;
typedef bool Bool;
typedef char Char;
typedef signed char Byte;
typedef short Short;
typedef unsigned short UnsignedShort;
typedef Int Color;
#ifndef TRUE
#define TRUE true
#define FALSE false
#endif
#define stricmp _strcmpi
#define PI 3.14159265359f

extern "C" __declspec(dllimport) int __cdecl isspace( int c );

struct RGBColor { Real red, green, blue; };
struct RGBAColorInt { UnsignedInt red, green, blue, alpha; };

// Retail 0x00850900. The game's GameMakeColor (0x00083400) has the same code; this is this unit's own.
inline Color Rva00850900MakeColor( unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha )
{
	return (alpha << 24) | (red << 16) | (green << 8) | (blue);
}

namespace rts
{
	template <class T> struct less_than_nocase
	{
		bool operator()( const T &a, const T &b ) const { return a.compareNoCase( b ) < 0; }
	};
}

// Short StringBase members retail has pasted in here.
template <> inline bool StringBase<char>::isEmpty() const { return m_data == 0 || m_data->length == 0; }
template <> inline void StringBase<char>::set( const char *s ) { set( s, s ? strlen( s ) : 0 ); }
template <> inline void StringBase<char>::concat( char c ) { concat( &c, 1 ); }
template <> inline bool StringBase<char>::endsWith( const char *s ) const { return endsWith( s, strlen( s ) ); }
template <> inline const char *StringBase<char>::find( char c ) const
{
	const char *p = str();
	const char *end = p + getLength();
	for( ; p != end; ++p )
		if( *p == c )
			return p;
	return NULL;
}
inline AsciiString &AsciiString::operator=( const char *s ) { StringBase<char>::set( s ); return *this; }

typedef std::set<AsciiString, rts::less_than_nocase<AsciiString> > FilenameList;

class File
{
public:
	virtual ~File();
	virtual Bool open( const Char *filename, Int access );
	virtual void close( void );
};

class FileSystem
{
public:
	File *openFile( const Char *filename, Int access );
	void getFileListInDirectory( const AsciiString &directory, const AsciiString &searchName, FilenameList &filenameList, bool searchSubdirectories ) const;
};

extern FileSystem *TheFileSystem;

class Xfer
{
public:
	virtual void slot00( void );
	virtual void slot01( void );
	virtual void slot02( void );
	virtual void slot03( void );
	virtual void slot04( void );
	virtual void slot05( void );
	virtual void slot06( void );
	virtual void slot07( void );
	virtual void slot08( void );
	virtual void xferUser( void *data, Int dataSize );	// +0x24
};

extern void setFPMode();

enum INILoadType
{
	INI_LOAD_INVALID,
	INI_LOAD_OVERWRITE,
	INI_LOAD_CREATE_OVERRIDES,
	INI_LOAD_MULTIFILE
};

enum { INI_MAX_CHARS_PER_LINE = 1028 };

class INI;

typedef const char * const *ConstCharPtrArray;
struct LookupListRec { const char *name; Int value; };
typedef const LookupListRec *ConstLookupListRecArray;
typedef void (*INIBlockParse)( INI *ini );
typedef void (*INIFieldParseProc)( INI *ini, void *instance, void *store, const void *userData );

// One entry per INI block type; its constructor puts it at the head of the list. The
// accessors keep their addresses as names: neither WorldBuilder nor Zero Hour has them.
struct BlockParse
{
	static const BlockParse *Rva00850720First();
	const BlockParse *Rva00850730Next() const { return next; }
	const char *Rva00850740Token() const { return token; }
	INIBlockParse Rva00850750Parse() const { return parse; }

	BlockParse *next;
	const char *token;
	INIBlockParse parse;
};
extern BlockParse *theBlockParseList;
inline const BlockParse *BlockParse::Rva00850720First() { return theBlockParseList; }

struct FieldParse
{
	const char *token;
	INIFieldParseProc parse;
	const void *userData;
	Int offset;
};

class MultiIniFieldParse
{
private:
	enum { MAX_MULTI_FIELDS = 16 };

	const FieldParse *m_fieldParse[MAX_MULTI_FIELDS];
	UnsignedInt m_extraOffset[MAX_MULTI_FIELDS];
	Int m_count;

public:
	MultiIniFieldParse() : m_count( 0 )
	{
		for( Int i = 0; i < MAX_MULTI_FIELDS; i++ )
		{
			m_extraOffset[i] = 0;
			m_fieldParse[i] = 0;
		}
	}

	void add( const FieldParse *f, UnsignedInt e = 0 )
	{
		if( m_count < MAX_MULTI_FIELDS )
		{
			m_fieldParse[m_count] = f;
			m_extraOffset[m_count] = e;
			++m_count;
		}
		else
		{
			throw 1;
		}
	}

	Int getCount() const { return m_count; }
	const FieldParse *getNthFieldParse( Int i ) const { return m_fieldParse[i]; }
	UnsignedInt getNthExtraOffset( Int i ) const { return m_extraOffset[i]; }
};

typedef void (*BuildMultiIniFieldProc)( MultiIniFieldParse &p );

#define INI_PARSER( name ) static void name( INI *ini, void *instance, void *store, const void *userData )

class INI
{
public:
	INI();
	~INI();

	void load( AsciiString filename, INILoadType loadType, Xfer *pXfer );
	bool loadBlock( AsciiString filename, AsciiString blockType, AsciiString blockName, INILoadType loadType, Xfer *pXfer );
	void load( AsciiString filename, int loadType, Xfer *pXfer, void (*parse)( INI *ini ) );
	void loadDirectory( AsciiString dirName, bool subdirs, INILoadType loadType, Xfer *pXfer, int );

	void initFromINI( void *what, const FieldParse *parseTable );
	void initFromINIMulti( void *what, const MultiIniFieldParse &parseTableList );
	void initFromINIMultiProc( void *what, BuildMultiIniFieldProc proc );

	Int getLineNum( void ) const;
	AsciiString getFilename( void ) const { return m_filename; }
	Bool isEOF( void ) const { return m_endOfFile; }
	const char *getSeps( void ) const { return m_seps; }
	const char *getSepsPercent( void ) const { return m_sepsPercent; }
	const char *getSepsColon( void ) const { return m_sepsColon; }
	const char *getSepsQuote( void ) const { return m_sepsQuote; }

	const char *getNextToken( const char *seps = NULL )
	{
		if( !seps )
			seps = m_seps;
		const char *token = ::strtok( NULL, seps );
		if( !token )
			throw INIException( 3, "Expected additional data after '%s'", seps );
		return token;
	}

	const char *getNextTokenOrNull( const char *seps = NULL )
	{
		if( !seps )
			seps = m_seps;
		const char *token = ::strtok( NULL, seps );
		return token;
	}

	const char *getNextTokenPreprocess( const char *seps );
	const char *getNextSubToken( const char *expected );
	AsciiString getNextAsciiString();
	AsciiString Rva00851FA0Read();
	AsciiString getNextQuotedAsciiString();

	static const char *preprocessMacro( const char *token );
	static Bool scanBool( const char *token );
	static Int scanInt( const char *token );
	static UnsignedInt scanUnsignedInt( const char *token );
	static Real scanReal( const char *token );
	static Real scanPercentToReal( const char *token );
	static Int scanIndexList( const char *token, ConstCharPtrArray nameList );
	static Int scanLookupList( const char *token, ConstLookupListRecArray lookupList );

	static Bool isDeclarationOfType( AsciiString blockType, AsciiString blockName, char *bufferToCheck );
	static Bool isEndOfBlock( char *bufferToCheck );

	INI_PARSER( parseBitString8 ); INI_PARSER( parseBitString16 ); INI_PARSER( parseBitString32 );
	INI_PARSER( parseIndexList ); INI_PARSER( parseByteSizedIndexList ); INI_PARSER( parseLookupList );
	INI_PARSER( parseByte ); INI_PARSER( parseUnsignedByte ); INI_PARSER( parseShort ); INI_PARSER( parseUnsignedShort );
	INI_PARSER( parseInt ); INI_PARSER( parseUnsignedInt ); INI_PARSER( parseReal ); INI_PARSER( parsePositiveNonZeroReal );
	INI_PARSER( parseNonNegativeReal ); INI_PARSER( parseNonPositiveReal ); INI_PARSER( parseAngleReal );
	INI_PARSER( parseSecondsToMillis ); INI_PARSER( parseBool ); INI_PARSER( parseBitInInt32 ); INI_PARSER( parsePercentToReal );
	INI_PARSER( parseRGBColor ); INI_PARSER( parseRGBAColorInt ); INI_PARSER( parseColorInt );
	INI_PARSER( parseCoord3D ); INI_PARSER( parseCoord2D ); INI_PARSER( parseICoord2D );
	INI_PARSER( parseAsciiString ); INI_PARSER( parseQuotedAsciiString ); INI_PARSER( parseRva008522A0 );

protected:
	static Bool isValidINIFilename( const char *filename );
	void prepFile( AsciiString filename, INILoadType loadType );
	void unPrepFile();
	void readLine( void );
	void parseLine( AsciiString filename );

	File *m_file;					// +0x000
	AsciiString m_filename;				// +0x004
	INILoadType m_loadType;				// +0x008
	UnsignedInt m_lineNum;				// +0x00c
	char m_buffer[INI_MAX_CHARS_PER_LINE];		// +0x010
	const char *m_seps;				// +0x414
	const char *m_sepsPercent;
	const char *m_sepsColon;
	const char *m_sepsQuote;
	const char *m_blockEndToken;
	const char *m_endScriptToken;
	Bool m_endOfFile;				// +0x42c
	char m_curBlockStart[INI_MAX_CHARS_PER_LINE];	// +0x42d
	TextFile m_lines;				// +0x834
};

// INI's constructor (0x00851230) and destructor (0x008512E0) belong here too. They need
// TextFile's, which are blocked; see
// targets/game/reverse/identity_evidence/ini-library-ini.md.

static Xfer *s_xfer = NULL;
BlockParse *theBlockParseList = NULL;

// The hash INI::preprocessMacro takes over a token.
__forceinline UnsignedInt Rva00850790Hash(const char *text)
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

Bool INI::isValidINIFilename( const char *filename )
{
	if( filename == NULL )
		return FALSE;

	Int len = strlen( filename );
	if( len < 3 )
		return FALSE;

	if( filename[ len - 1 ] != 'I' && filename[ len - 1 ] != 'i' )
		return FALSE;

	if( filename[ len - 2 ] != 'N' && filename[ len - 2 ] != 'n' )
		return FALSE;

	if( filename[ len - 3 ] != 'I' && filename[ len - 3 ] != 'i' )
		return FALSE;

	return TRUE;

} 

Int INI::getLineNum( void ) const
{
	return m_lines.rva009CBC90( m_lineNum );
}

static INIBlockParse findBlockParse(const char* token)
{
	for (const BlockParse* parse = BlockParse::Rva00850720First(); parse; parse = parse->Rva00850730Next())
	{
		if (strcmp( parse->Rva00850740Token(), token ) == 0)
		{
			return parse->Rva00850750Parse();
		}
	}
	return NULL;
}

static INIFieldParseProc findFieldParse(const FieldParse* parseTable, const char* token, int& offset, const void*& userData)
{
	for (const FieldParse* parse = parseTable; parse->token; ++parse)
	{
		if (strcmp(parse->token, token) == 0)
		{
			offset = parse->offset;
			userData = parse->userData;
			return parse->parse;
		}
	}
	if (!parse->token && parse->parse)
	{
		offset = parse->offset;
		userData = token;
		return parse->parse;
	}
	return NULL;
}

Int INI::scanIndexList(const char* token, ConstCharPtrArray nameList)
{
	if( nameList == NULL || nameList[ 0 ] == NULL )
		throw INIException(2, "INTERNAL ERROR! scanIndexList: No name list provided!");

	// search for matching name
	Int count = 0;
	for(ConstCharPtrArray name = nameList; *name; name++, count++ )
	{
		if( stricmp( *name, token ) == 0 )
		{
			return count;
		}
	}

	throw INIException(3, "Token '%s' is not a valid member of the index list", token);
}

Int INI::scanLookupList(const char* token, ConstLookupListRecArray lookupList)
{
	if( lookupList == NULL || lookupList[ 0 ].name == NULL )
		throw INIException(2, "INTERNAL ERROR! scanLookupList: No name list provided!");

	// search for matching name
	for( const LookupListRec* lookup = &lookupList[0]; lookup->name; lookup++ )
	{
		if( stricmp( lookup->name, token ) == 0 )
			return lookup->value;
	}

	throw INIException(3, "Token '%s' is not a valid member of the lookup list", token);
}

const char* INI::getNextSubToken(const char* expected)
{
	const char* token = getNextToken(getSepsColon());
	if (stricmp(token, expected) != 0)
		throw INIException(3, "Expected '%s' but found '%s'", expected, token);
	return getNextToken(getSepsColon());
}

Bool INI::isEndOfBlock( char *bufferToCheck )
{
	Bool retVal = true;
	if (!bufferToCheck) {
		return false;
	}

	// DO NOT RETURN EARLY FROM THIS FUNCTION (beyond this point)
	// we have to restore the bufferToCheck to its previous state before returning, so 
	// it is important to get through all the checks.
	
	static const char* endString = "End";
	int endStringLength = strlen(endString);
	char restoreChar;
	char *tempBuff = bufferToCheck;
	

	while (isspace(*tempBuff)) {
		++tempBuff;
	}
	
	if (strlen(tempBuff) > endStringLength) {
		restoreChar = tempBuff[endStringLength];
		tempBuff[endStringLength] = 0;
		
		if (stricmp(endString, tempBuff) != 0) {
			retVal = false;
		}

		tempBuff[endStringLength] = restoreChar;
		tempBuff = tempBuff + endStringLength;
	} else {
		retVal = false;
	}

	while (strlen(tempBuff)) {
		retVal = retVal && isspace(tempBuff[0]);
		++tempBuff;
	}

	return retVal;
}

inline void INI::unPrepFile()
{
	m_lines.clear();
	m_filename = "None";
	m_loadType = INI_LOAD_INVALID;
	m_lineNum = 0;
	m_endOfFile = FALSE;
	s_xfer = NULL;
}

void INI::parseBitString32( INI* ini, void * /*instance*/, void *store, const void* userData )
{
	ConstCharPtrArray flagList = (ConstCharPtrArray)userData;
	UnsignedInt *bits = (UnsignedInt *)store;

	if( flagList == NULL || flagList[ 0 ] == NULL)
	{
		throw INIException( 2, "INTERNAL ERROR! parseBitString32: No flag list provided!" );
	}

	volatile Bool foundNormal = false;
	Bool foundAddOrSub = false;

	for (const char *token = ini->getNextTokenOrNull(); token != NULL; token = ini->getNextTokenOrNull())
	{
		if (_strcmpi(token, "NONE") == 0)
		{
			if (foundNormal || foundAddOrSub)
			{
				throw INIException( 2, "you may not mix normal and +- ops in bitstring lists" );
			}
			*bits = 0;
			break;
		}

		if (token[0] == '+')
		{
			if (foundNormal)
			{
				throw INIException( 2, "you may not mix normal and +- ops in bitstring lists" );
			}
			Int bitIndex = INI::scanIndexList(token + 1, flagList);
			*bits |= (1 << bitIndex);
			foundAddOrSub = true;
		}
		else if (token[0] == '-')
		{
			if (foundNormal)
			{
				throw INIException( 2, "you may not mix normal and +- ops in bitstring lists" );
			}
			Int bitIndex = INI::scanIndexList(token + 1, flagList);
			*bits &= ~(1 << bitIndex);
			foundAddOrSub = true;
		}
		else
		{
			if (foundAddOrSub)
			{
				throw INIException( 2, "you may not mix normal and +- ops in bitstring lists" );
			}

			if (!foundNormal)
				*bits = 0;

			Int bitIndex = INI::scanIndexList(token, flagList);
			*bits |= (1 << bitIndex);
			foundNormal = true;
		}
	}
}

void INI::parseIndexList( INI* ini, void * /*instance*/, void *store, const void* userData )
{
	ConstCharPtrArray nameList = (ConstCharPtrArray)userData;
	*(Int *)store = scanIndexList(ini->getNextToken(), nameList);
}

void INI::parseByteSizedIndexList( INI* ini, void * /*instance*/, void *store, const void* userData )
{
	ConstCharPtrArray nameList = (ConstCharPtrArray)userData;
	Int value = scanIndexList(ini->getNextToken(), nameList);
	if (value < 0 || value > 255)
	{
		// retail throws a plain int 1 here, not ERROR_BUG: the ThrowInfo these sites
		// push (0x012454C0) describes ".H" (int), and ERROR_BUG really is 0xdead0001
		// in BFME -- ini.cpp's matched parseScience carries that immediate.
		throw 1;
	}
	*(Byte *)store = (Byte)value;
}

void INI::parseLookupList( INI* ini, void * /*instance*/, void *store, const void* userData )
{
	ConstLookupListRecArray lookupList = (ConstLookupListRecArray)userData;
	*(Int *)store = scanLookupList(ini->getNextToken(), lookupList);
}

INI::INI() :
	m_file( NULL ),
	m_filename( "None" ),
	m_loadType( INI_LOAD_INVALID ),
	m_lineNum( 0 ),
	m_seps( " \n\r\t=" ),
	m_sepsPercent( " \n\r\t=%%" ),
	m_sepsColon( " \n\r\t=:" ),
	m_sepsQuote( "\"\n=" ),
	m_blockEndToken( "END" ),
	m_endScriptToken( "ENDSCRIPT" ),
	m_endOfFile( FALSE )
{
	m_buffer[0] = 0;
	m_curBlockStart[0] = 0;
}

INI::~INI()
{
}

void INI::parseLine( AsciiString filename )
{
	// the first word is the type of data we're processing
	const char *token = strtok( m_buffer, m_seps );
	if( token )
	{
		INIBlockParse parse = findBlockParse(token);
		if (parse)
		{
			strcpy(m_curBlockStart, m_buffer);
			try
			{
				(*parse)( this );
			}
			catch( INIException& e )
			{
				// The block parser already said what went wrong; this only adds
				// where. Note it reads m_filename rather than the filename
				// argument -- retail loads this+4 at all three throw sites, even
				// though it takes the name by value and destroys it on the way
				// out.
				throw INIException( e.m_argCount,
					"%s\n\nError parsing INI block '%s' in file '%s'.",
					e.mFailureMessage, token, m_filename.str() );
			}
			catch (...)
			{
				throw INIException( 8,
					"Unknown error parsing INI block '%s' in file '%s'.",
					token, m_filename.str() );
			}
			strcpy(m_curBlockStart, "NO_BLOCK");
		}
		else
		{
			throw INIException( 5,
				"Unknown block '%s'.\n\nError parsing INI block '%s' in file '%s'.",
				token, token, m_filename.str() );
		}
	}
}

void INI::readLine( void )
{
	if( m_lineNum < (UnsignedInt)m_lines.getNumLines() )
	{
		const char *line = m_lines.getText( m_lineNum++ );
		strncpy( m_buffer, line, INI_MAX_CHARS_PER_LINE - 1 );
		m_buffer[ INI_MAX_CHARS_PER_LINE - 1 ] = 0;
	}
	else
	{
		m_endOfFile = TRUE;
		m_buffer[0] = 0;
	}

	if (s_xfer)
	{
		s_xfer->xferUser( m_buffer, sizeof( char ) * strlen( m_buffer ) );
	}
}

AsciiString INI::getNextQuotedAsciiString()
{
	AsciiString result;
	char buff[INI_MAX_CHARS_PER_LINE];
	buff[0]=0;

	const char *token = getNextTokenOrNull();	// if null, just leave an empty string
	if (token != NULL)
	{
		if (token[0] != '\"') 
		{	
			// if token is simply "
			result.StringBase<char>::set(token,strlen(token));	// Start following the "
		}
		else
		{	int strLen=0;
			Bool done=FALSE;
			if ((strLen=strlen(token)) > 1)
			{
				strcpy(buff, &token[1]);	//skip the starting quote
				//Check for end of quoted string.  Checking here fixes cases where quoted string on same line with other data.
				if (buff[strLen-2]=='"')	//skip ending quote if present
				{	buff[strLen-2]='\0';
					done=TRUE;
				}
			}

			if (!done)
			{
				token = getNextToken(getSepsQuote());
				
				if (strlen(token) > 1 && token[1] != '\t')
				{
					strcat(buff, " ");
					strcat(buff, token);
				}
				else
				{	Int buflen=strlen(buff);
					if (buff[buflen-1]=='\"')
						buff[buflen-1]='\0';
				}
			}
			result.StringBase<char>::set(buff,strlen(buff));
		}
	}
	return result;
}

AsciiString INI::getNextAsciiString()
{
	AsciiString result;

	const char *token = getNextTokenOrNull();	// if null, just leave an empty string
	if (token != NULL)
	{
		if (token[0] != '"')
		{
			// Retail keeps this arm's length calculation in the caller and calls
			// StringBase::set(const char *, int) directly at 0x00887D20.
			StringBase<char> *base = (StringBase<char> *)&result;
			base->set( token, strlen(token) );
		}
		else
		{
			static char buff[INI_MAX_CHARS_PER_LINE];
			buff[0] = 0;
			if (strlen(token) > 1)
			{
				strcpy(buff, &token[1]);
			}

			token = getNextTokenOrNull(getSepsQuote());
			if (token)
			{
				if (strlen(token) > 1 && token[1] != '\t')
				{
					strcat(buff, " ");
				}
				strcat(buff, token);
				result.StringBase<char>::set(buff);
			}
			else
			{
				Int len = strlen(buff);
				if (len && buff[len-1] == '"')
				{
					buff[len-1] = 0;
				}
				result.StringBase<char>::set(buff);
			}
		}
	}
	return result;
}

void INI::parseBitString8( INI* ini, void * /*instance*/, void *store, const void* userData )
{
	UnsignedInt tmp;
	INI::parseBitString32(ini, NULL, &tmp, userData);
	if (tmp & 0xffffff00)
	{
		throw 1;
	}
	*(Byte*)store = (Byte)tmp;
}

void INI::parseBitString16( INI* ini, void * /*instance*/, void *store, const void* userData )
{
	UnsignedInt tmp;
	INI::parseBitString32(ini, NULL, &tmp, userData);
	if (tmp & 0xffff0000)
	{
		throw 1;
	}
	*(UnsignedShort*)store = (UnsignedShort)tmp;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic( _ReadWriteBarrier )

void INI::initFromINIMulti(void *what, const MultiIniFieldParse& parseTableList)
{
	Bool done = FALSE;
	if (what == NULL)
	{
		throw INIException(1, "INI::initFromINI - Invalid parameters supplied!");
	}

	while (!done)
	{
		readLine();
		const char *field = strtok(m_buffer, getSeps());
		if (field != NULL)
		{
			if (_strcmpi(field, m_blockEndToken) == 0)
				done = TRUE;
			else
			{

			Bool found = FALSE;
			for (Int tableIndex = 0; tableIndex < parseTableList.getCount(); ++tableIndex)
			{
				Int offset = 0;
				const void *userData = NULL;
				INIFieldParseProc parse = findFieldParse(
					parseTableList.getNthFieldParse(tableIndex), field, offset, userData);
				if (parse != NULL)
				{

				try
				{
					parse(this, what,
						(char *)what + offset + parseTableList.getNthExtraOffset(tableIndex),
						userData);
				}
				catch (INIException& e)
				{
					const char *token = field;
                    const char *message;
                    Int argCount;
                    const char *filenameText;
                    // One full expression keeps the filename temporary alive through
                    // construction of the replacement exception. Sequence its string
                    // access before reading the caught exception, as retail does.
                    // The compiler barrier emits no instruction; it prevents MSVC 7.1
                    // from hoisting those reads ahead of the filename access.
                    (filenameText = INI::getFilename().str(),
                     _ReadWriteBarrier(),
                     message = e.mFailureMessage,
                     argCount = e.m_argCount,
                     throw INIException(argCount,
                        "%s\n\nError parsing field '%s' in block '%s' in file '%s', line %i.\n",
                        message, token, m_curBlockStart, filenameText,
                        getLineNum()));

				}
				catch (...)
				{
					throw INIException(8,
						"Unknown error parsing field '%s' in block '%s' in file '%s', line %i.\n",
						field, m_curBlockStart, INI::getFilename().str(), getLineNum());
				}

				found = TRUE;
				break;
				}
			}

			if (!found)
			{
				throw INIException(5, "Unknown field '%s' in block '%s'.\n\n"
					"Error parsing field '%s' in block '%s' in file '%s', line %i.\n",
					field, m_curBlockStart, field, m_curBlockStart,
					INI::getFilename().str(), getLineNum());
			}
			}
		}

		if (done == FALSE && INI::isEOF() == TRUE)
		{
			throw INIException(4, "Missing '%s' token.\n\n"
				"Error parsing block '%s' in file '%s', line %i.\n",
				m_blockEndToken, m_curBlockStart, INI::getFilename().str(), getLineNum());
		}
	}
}

bool __cdecl INI::isDeclarationOfType(AsciiString blockType,
	AsciiString blockName, char *bufferToCheck)
{
	bool retVal = true;
	if (!bufferToCheck || blockType.isEmpty() || blockName.isEmpty()) {
		return false;
	}

	char restoreChar;
	char *tempBuff = bufferToCheck;
	int blockTypeLength = blockType.getLength();
	int blockNameLength = blockName.getLength();

	while (isspace(*tempBuff)) {
		++tempBuff;
	}

	if (strlen(tempBuff) > blockTypeLength) {
		restoreChar = tempBuff[blockTypeLength];
		tempBuff[blockTypeLength] = 0;

		if (stricmp(blockType.str(), tempBuff) != 0) {
			retVal = false;
		}

		tempBuff[blockTypeLength] = restoreChar;
		tempBuff = tempBuff + blockTypeLength;
	} else {
		retVal = false;
	}

	while (isspace(*tempBuff)) {
		++tempBuff;
	}

	if (strlen(tempBuff) > blockNameLength) {
		restoreChar = tempBuff[blockNameLength];
		tempBuff[blockNameLength] = 0;

		if (stricmp(blockName.str(), tempBuff) != 0) {
			retVal = false;
		}

		tempBuff[blockNameLength] = restoreChar;
		tempBuff = tempBuff + blockNameLength;
	} else {
		retVal = false;
	}

	while (strlen(tempBuff)) {
		retVal = retVal && isspace(tempBuff[0]);
		++tempBuff;
	}

	return retVal;
}

void INI::parseAsciiString( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	AsciiString* asciiString = (AsciiString *)store;
	*asciiString = ini->getNextAsciiString();
}

void INI::parseQuotedAsciiString( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	AsciiString* asciiString = (AsciiString *)store;
	*asciiString = ini->getNextQuotedAsciiString();
}

// Retail 0x00851FA0: the lines up to the EndScript token, joined.
AsciiString INI::Rva00851FA0Read()
{
	AsciiString script;
	for (;;)
	{
		readLine();
		AsciiString line( m_buffer );
		const char *token = strtok( m_buffer, getSeps() );
		if (token != NULL && stricmp( m_endScriptToken, token ) == 0)
			break;
		script.StringBase<char>::concat( line.str(), line.getLength() );
	}
	return script;
}

void INI::parseRva008522A0( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	AsciiString* asciiString = (AsciiString *)store;
	*asciiString = ini->Rva00851FA0Read();
}

void INI::initFromINI( void *what, const FieldParse* parseTable )
{
	MultiIniFieldParse p;
	p.add(parseTable);
	initFromINIMulti(what, p);
}

void INI::initFromINIMultiProc( void *what, BuildMultiIniFieldProc proc )
{
	MultiIniFieldParse p;
	(*proc)(p);
	initFromINIMulti(what, p);
}

typedef _STL::hash_map<UnsignedInt, AsciiString> INIMacroMap;

// The #define macros of all files, by the hash of their name.
extern "C" { INIMacroMap __identifier( "?TheBfmeObject_00C70E60@@3VGen_00C70E60Target@@A" ); }
#define TheINIMacroHash __identifier( "?TheBfmeObject_00C70E60@@3VGen_00C70E60Target@@A" )

const char *INI::preprocessMacro( const char *token )
{
	char c = token[0];
	if( c <= '9' && c >= '0' && c != '-' )
		return token;

	unsigned int hash = 0;
	unsigned int shift = 0;
	if( *token != 0 )
	{
		const char *p = token;
		do
		{
			shift = ( *p + shift ) & 0x1f;
			hash ^= ( 1u << shift );
			++p;
		} while( *p != 0 );
	}

	INIMacroMap::const_iterator it = TheINIMacroHash.find( hash );
	if( it != TheINIMacroHash.end() )
		return it->second.str();
	return token;
}

Bool INI::scanBool(const char* token)
{
	const char *text = preprocessMacro(token);
	if (stricmp(text, "yes") == 0)
		return TRUE;
	if (stricmp(text, "no") == 0)
		return FALSE;
	throw INIException(3, "invalid boolean token %s -- expected Yes or No", token);
}

const char *INI::getNextTokenPreprocess( const char *seps )
{
	if( !seps )
		seps = m_seps;
	const char *token = strtok( 0, seps );
	if( !token )
		throw INIException( 3, "Expected additional data after '%s'", seps );
	return preprocessMacro( token );
}

Int INI::scanInt( const char *token )
{
	Int value;
	const char *text = preprocessMacro( token );
	if( sscanf( text, "%d", &value ) != 1 )
		throw INIException( 3, "Expected signed integer value or predefined macro, but found '%s'", text );
	return value;
}

UnsignedInt INI::scanUnsignedInt(const char* token)
{
	UnsignedInt value;
	const char *text = preprocessMacro(token);
	if (sscanf(text, "%u", &value) != 1)
		throw INIException(3, "Expected unsigned integer value or predefined macro, but found '%s'", text);
	return value;
}

Real INI::scanReal(const char* token)
{
	Real value;
	const char *text = preprocessMacro(token);
	if (sscanf(text, "%f", &value) != 1)
		throw INIException(3, "Expected floating point value or predefined macro, but found '%s'", text);
	return value;
}

Real INI::scanPercentToReal( const char *token )
{
	return scanReal( token ) * 0.01f;
}

void INI::parseByte( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();
	Int value = scanInt(token);
	if (value < -128 || value > 127)
	{
		// retail throws a plain int 1 here, not ERROR_BUG: the ThrowInfo these sites
		// push (0x012454C0) describes ".H" (int), and ERROR_BUG really is 0xdead0001
		// in BFME -- ini.cpp's matched parseScience carries that immediate.
		throw 1;
	}
	*(Byte *)store = (Byte)value;
}

void INI::parseUnsignedByte( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();
	Int value = scanInt(token);
	if (value < 0 || value > 255)
	{
		// retail throws a plain int 1 here, not ERROR_BUG: the ThrowInfo these sites
		// push (0x012454C0) describes ".H" (int), and ERROR_BUG really is 0xdead0001
		// in BFME -- ini.cpp's matched parseScience carries that immediate.
		throw 1;
	}
	*(Byte *)store = (Byte)value;
}

void INI::parseShort( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();
	Int value = scanInt(token);
	if (value < -32768 || value > 32767)
	{
		// retail throws a plain int 1 here, not ERROR_BUG: the ThrowInfo these sites
		// push (0x012454C0) describes ".H" (int), and ERROR_BUG really is 0xdead0001
		// in BFME -- ini.cpp's matched parseScience carries that immediate.
		throw 1;
	}
	*(Short *)store = (Short)value;
}

void INI::parseUnsignedShort( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();
	Int value = scanInt(token);
	if (value < 0 || value > 65535)
	{
		// retail throws a plain int 1 here, not ERROR_BUG: the ThrowInfo these sites
		// push (0x012454C0) describes ".H" (int), and ERROR_BUG really is 0xdead0001
		// in BFME -- ini.cpp's matched parseScience carries that immediate.
		throw 1;
	}
	*(UnsignedShort *)store = (UnsignedShort)value;
}

void INI::parseInt( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	*(Int *)store = scanInt(ini->getNextToken());
}

void INI::parseUnsignedInt( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();
	*(UnsignedInt *)store = scanUnsignedInt(token);

}

void INI::parseReal( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();
	*(Real *)store = scanReal(token);

}

void INI::parsePositiveNonZeroReal( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();
	*(Real *)store = scanReal(token);
	if (*(Real *)store <= 0.0f)
		throw INIException(3, "invalid Real value %1.7f -- expected > 0", *(Real *)store);

}

void INI::parseNonNegativeReal( INI *ini, void *, void *store, const void * )
{
	Real value = scanReal( ini->getNextToken() );
	*(Real *)store = value;
	if( value < 0.0f )
		throw INIException( 3, "invalid Real value %1.7f -- expected >= 0", value );
}

void INI::parseNonPositiveReal( INI *ini, void *, void *store, const void * )
{
	Real value = scanReal( ini->getNextToken() );
	*(Real *)store = value;
	if( value > 0.0f )
		throw INIException( 3, "invalid Real value %1.7f -- expected <= 0", value );
}

void INI::parseAngleReal( INI *ini, void * /*instance*/, 
																			void *store, const void *userData )
{
	const char *token = ini->getNextToken();

	const Real RADS_PER_DEGREE = PI / 180.0f;
	*(Real *)store = scanReal( token ) * RADS_PER_DEGREE;

}

void INI::parseSecondsToMillis( INI *ini, void *, void *store, const void * )
{
	const char *token = ini->getNextToken();
	*(UnsignedInt *)store = (UnsignedInt)(scanReal( token ) * 1000.0f);
}

void INI::parseBool( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	*(Bool*)store = INI::scanBool(ini->getNextToken());
}

void INI::parseBitInInt32( INI *ini, void *instance, void *store, const void* userData )
{
	UnsignedInt* s = (UnsignedInt*)store;
	UnsignedInt mask = (UnsignedInt)userData;

	if (INI::scanBool(ini->getNextToken()))
		*s |= mask;
	else
		*s &= ~mask;
}

void INI::parsePercentToReal( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken(ini->getSepsPercent());
	Real *theReal = (Real *)store;
	*theReal = scanPercentToReal(token);

}

void INI::parseRGBColor( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char* names[3] = { "R", "G", "B" };
	Int colors[3];
	for( Int i = 0; i < 3; i++ )
	{
		colors[i] = scanInt(ini->getNextSubToken(names[i]));
		if( colors[ i ] < 0 || colors[ i ] > 255 )
			throw INIException(3, "color value %s=%i out of range (0..255)", names[i], colors[i]);
	}

	// Retail multiplies by the 1/255 constant at 0x0107C64C rather than dividing.
	RGBColor *theColor = (RGBColor *)store;
	theColor->red		= (Real)colors[ 0 ] * (1.0f / 255.0f);
	theColor->green = (Real)colors[ 1 ] * (1.0f / 255.0f);
	theColor->blue	= (Real)colors[ 2 ] * (1.0f / 255.0f);

}

void INI::parseRGBAColorInt( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char* names[4] = { "R", "G", "B", "A" };
	Int colors[4];
	for( Int i = 0; i < 4; i++ )
	{
		const char* token = ini->getNextTokenOrNull(ini->getSepsColon());
		if (token == NULL)
		{
			if (i < 3)
				throw INIException(3, "can't omit value for color %s", names[i]);
			else
			{
				// it's ok for A to be omitted.
				colors[i] = 255;
			}
		}
		else
		{
			// if present, the token must match.
			if (stricmp(token, names[i]) != 0)
				throw INIException(3, "expected '%s'", names[i]);
			colors[i] = scanInt(ini->getNextToken(ini->getSepsColon()));
		}
		if( colors[ i ] < 0 || colors[ i ] > 255 )
			throw INIException(3, "color value %s=%i out of range (0..255)", names[i], colors[i]);
	}

	//
	// assign the color components to the "RGBColorInt" pointer at 'store', keep
	// the numbers as between 0 and 255
	//
	RGBAColorInt *theColor = (RGBAColorInt *)store;
	theColor->red		= colors[ 0 ];
	theColor->green = colors[ 1 ];
	theColor->blue	= colors[ 2 ];
	theColor->alpha = colors[ 3 ];

}

void INI::parseColorInt( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char* names[4] = { "R", "G", "B", "A" };
	Int colors[4];
	for( Int i = 0; i < 4; i++ )
	{
		const char* token = ini->getNextTokenOrNull(ini->getSepsColon());
		if (token == NULL)
		{
			if (i < 3)
				throw INIException(3, "can't omit value for color %s", names[i]);
			else
			{
				// it's ok for A to be omitted.
				colors[i] = 255;
			}
		}
		else
		{
			// if present, the token must match.
			if (stricmp(token, names[i]) != 0)
				throw INIException(3, "expected '%s'", names[i]);
			colors[i] = scanInt(ini->getNextToken(ini->getSepsColon()));
		}
		if( colors[ i ] < 0 || colors[ i ] > 255 )
			throw INIException(3, "color value %s=%i out of range (0..255)", names[i], colors[i]);
	}

	//
	// assign the color components to the "Color" pointer at 'store', keep
	// the numbers as between 0 and 255
	//
	Color *theColor = (Color *)store;
	*theColor = Rva00850900MakeColor(colors[0], colors[1], colors[2], colors[3]);

}

void INI::parseCoord3D( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	Coord3D *theCoord = (Coord3D *)store;

	theCoord->x = scanReal(ini->getNextSubToken("X"));
	theCoord->y = scanReal(ini->getNextSubToken("Y"));
	theCoord->z = scanReal(ini->getNextSubToken("Z"));

}  // end parseCoord3D

void INI::parseCoord2D( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	Coord2D *theCoord = (Coord2D *)store;

	theCoord->x = scanReal(ini->getNextSubToken("X"));
	theCoord->y = scanReal(ini->getNextSubToken("Y"));

}  // end parseCoord2D

void INI::parseICoord2D( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	ICoord2D *theCoord = (ICoord2D *)store;

	theCoord->x = scanInt(ini->getNextSubToken("X"));
	theCoord->y = scanInt(ini->getNextSubToken("Y"));

}  // end parseICoord2D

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
	m_lines.ParseFile(m_file);
	m_file->close();
	m_file = 0;

	Int lineIndex = 0;
	for (; lineIndex < m_lines.getNumLines(); lineIndex++)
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

			bool duplicate = !TheINIMacroHash.insert( _STL::make_pair( Rva00850790Hash( name.str() ), value ) ).second;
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

void INI::load( AsciiString filename, INILoadType loadType, Xfer *pXfer )
{
	setFPMode(); // so we have consistent Real values for GameLogic -MDC

	s_xfer = pXfer;
	prepFile(filename, loadType);

	try
	{
		while( m_endOfFile == FALSE )
		{
			readLine();
			parseLine( filename );
		}
	}
	catch( INIException& e )
	{
		// Rebuilt rather than rethrown, and notably without unPrepFile: parseLine
		// has already wrapped whatever the block parser threw into an INIException
		// carrying the file and line, so this hop only has to keep it alive across
		// the frame.
		throw INIException( e.m_argCount, e.mFailureMessage );
	}
	catch (...)
	{
		unPrepFile();

		// propagate the exception.
		throw;
	}

	unPrepFile();

}  // end load

// EA's name: BFME 2's worldbuilder.exe has INI::loadBlock in this function's assertion.
bool INI::loadBlock( AsciiString filename, AsciiString blockType, AsciiString blockName,
	INILoadType loadType, Xfer *pXfer )
{
	setFPMode();
	s_xfer = pXfer;
	prepFile(filename, loadType);
	bool eof = false;

	try
	{
		while (m_endOfFile == eof)
		{
			readLine();
			if (isDeclarationOfType(blockType, blockName, m_buffer))
			{
				parseLine(filename);
				return true;
			}
		}
	}
	catch (...)
	{
		unPrepFile();
		throw;
	}

	unPrepFile();
	return eof;
}

void INI::load(AsciiString filename, int loadType, Xfer *pXfer,
	void (*parse)(INI *ini))
{
	setFPMode();

	s_xfer = pXfer;
	prepFile(filename, (INILoadType)loadType);

	try
	{
		while (m_endOfFile == 0)
		{
			readLine();

			const char *token = strtok(m_buffer, m_seps);
			if (token)
			{
				if (parse)
				{
					strcpy(m_curBlockStart, m_buffer);
					try
					{
						(*parse)(this);
					}
					catch (INIException &e)
					{
						const char *file = m_filename.str();
						char *message = e.mFailureMessage;
						int argCount = e.m_argCount;
						throw INIException(argCount,
							"%s\n\nError parsing INI block '%s' in file '%s'.",
							message, token, file);
					}
					catch (...)
					{
						throw INIException(8,
							"Unknown error parsing INI block '%s' in file '%s'.",
							token, m_filename.str());
					}
					strcpy(m_curBlockStart, "NO_BLOCK");
				}
				else
				{
					throw INIException(5,
						"Unknown block '%s'.\n\nError parsing INI block '%s' in file '%s'.",
						token, token, m_filename.str());
				}
			}
		}
	}
	catch (INIException &e)
	{
		throw INIException(e.m_argCount, e.mFailureMessage);
	}
	catch (...)
	{
		unPrepFile();
		throw;
	}

	unPrepFile();
}

void INI::loadDirectory( AsciiString dirName, bool subdirs, INILoadType loadType, Xfer *pXfer, int )
{
	// sanity
	if( dirName.isEmpty() )
		throw INIException( 0, NULL );

	try
	{
		FilenameList filenameList;
		if( !dirName.StringBase<char>::endsWith( "\\" ) )
			dirName.concat( '\\' );
		TheFileSystem->getFileListInDirectory( dirName, AsciiString( "*.ini" ), filenameList, TRUE );

		// Load the INI files in the dir now, in a sorted order.  This keeps things the same between machines
		// in a network game.
		AsciiString tempname;
		FilenameList::const_iterator it = filenameList.begin();
		while( it != filenameList.end() )
		{
			tempname = (*it).str() + dirName.getLength();
			if( tempname.find( '\\' ) == NULL && tempname.find( '/' ) == NULL )
			{
				// this file doesn't reside in a subdirectory, load it first.
				// INI.h's loadFile is the ledger's INI::load at 0x00853A20.
				load( *it, loadType, pXfer );
			}
			++it;
		}

		if( subdirs )
		{
			it = filenameList.begin();
			while( it != filenameList.end() )
			{
				tempname = (*it).str() + dirName.getLength();
				if( tempname.find( '\\' ) != NULL || tempname.find( '/' ) != NULL )
					load( *it, loadType, pXfer );
				++it;
			}
		}
	}
	catch( ... )
	{
		// propagate the exception
		throw;
	}
}  // end loadDirectory
