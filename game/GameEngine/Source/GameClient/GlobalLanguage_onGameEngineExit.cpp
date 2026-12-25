// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

#include <list>

typedef int Bool;
#include "../../Include/Common/ScalarTypes/Win32/DWORD.h"
typedef void *HANDLE;
typedef void *HMODULE;
typedef const char *LPCSTR;
typedef char *LPSTR;

#define NULL 0
#define MAX_PATH 260
#define INVALID_HANDLE_VALUE ((HANDLE)-1)

extern const char *g_Va012B53A8;

extern "C" __declspec(dllimport) HMODULE __stdcall LoadLibraryA( LPCSTR );
extern "C" __declspec(dllimport) void * __stdcall GetProcAddress( HMODULE, LPCSTR );
extern "C" __declspec(dllimport) Bool __stdcall FreeLibrary( HMODULE );
extern "C" __declspec(dllimport) DWORD __stdcall GetTempPathA( DWORD, LPSTR );
extern "C" __declspec(dllimport) HANDLE __stdcall FindFirstFileA( LPCSTR, void * );
extern "C" __declspec(dllimport) Bool __stdcall FindNextFileA( HANDLE, void * );
extern "C" __declspec(dllimport) Bool __stdcall FindClose( HANDLE );
extern "C" __declspec(dllimport) Bool __stdcall DeleteFileA( LPCSTR );
extern "C" __declspec(dllimport) Bool __stdcall RemoveDirectoryA( LPCSTR );

template <typename T>
class StringBase
{
	friend class AsciiString;

public:
	void set( const StringBase<T> &source );

private:
	StringBase() {}
	StringBase( const T *text );
	void releaseBuffer();
	char *m_data;
};

struct BfmeStringView
{
	char *m_data;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString
{
public:
	AsciiString() { m_data.m_data = NULL; }
	AsciiString( const char *text ) : m_data( text ) {}
	~AsciiString() { m_data.releaseBuffer(); }

	const char *str() const
	{
		static const char TheNullChr = 0;
		char *data = ((const BfmeStringView *)this)->m_data;
		return data ? data + 8 : &TheNullChr;
	}

	Bool isEmpty() const
	{
		return m_data.m_data == NULL || *(unsigned short *)(m_data.m_data + 4) == 0;
	}

	Bool isNotEmpty() const { return !isEmpty(); }

	__forceinline void clear()
	{
		m_data.set( TheEmptyString.m_data );
	}

	void format( AsciiString format, ... );

	static const AsciiString TheEmptyString;

private:
	StringBase<char> m_data;
};

struct BfmeFontEntry
{
	AsciiString sourcePath;
	AsciiString value;
};

struct BfmeFindData
{
	unsigned char header[ 44 ];
	char fileName[ MAX_PATH ];
	char alternateFileName[ 14 ];
	unsigned short padding;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GlobalLanguage.h
class GlobalLanguage
{
public:
	void onGameEngineExit();

private:
	typedef std::list<BfmeFontEntry> StringList;
	typedef StringList::iterator StringListIt;
	unsigned char m_unmodelled00[ 0x134 ];
	StringList m_localFonts;
};

void GlobalLanguage::onGameEngineExit()
{
	if( m_localFonts.size() )
	{
		HMODULE library = LoadLibraryA( "GDI32.DLL" );
		if( library )
		{
			typedef Bool (__stdcall *RemoveFontResourceExProc)( LPCSTR, DWORD, void * );
			RemoveFontResourceExProc removeFontResourceEx =
				(RemoveFontResourceExProc)GetProcAddress( library, "RemoveFontResourceExA" );
			if( removeFontResourceEx )
			{
				for( StringListIt it = m_localFonts.begin(); it != m_localFonts.end(); ++it )
				{
					if( !it->value.isEmpty() )
					{
						removeFontResourceEx( it->value.str(), 0x30, NULL );
						it->value.clear();
					}
				}
			}
			FreeLibrary( library );
		}
		m_localFonts.clear();
	}

	char tempPath[ MAX_PATH ];
	if( GetTempPathA( MAX_PATH, tempPath ) )
	{
		AsciiString fontDirectory;
		fontDirectory.format( "%s\\%s", tempPath, g_Va012B53A8 );

		AsciiString searchPath;
		searchPath.format( "%s\\lrf*.*", fontDirectory.str() );

		BfmeFindData findData;
		HANDLE findHandle = FindFirstFileA( searchPath.str(), &findData );
		while( findHandle != INVALID_HANDLE_VALUE )
		{
			AsciiString fontPath;
			fontPath.format( "%s\\%s", fontDirectory.str(), findData.fileName );
			DeleteFileA( fontPath.str() );

			if( !FindNextFileA( findHandle, &findData ) )
			{
				FindClose( findHandle );
				findHandle = INVALID_HANDLE_VALUE;
			}
		}

		RemoveDirectoryA( fontDirectory.str() );
	}
}
