// cl: /DNDEBUG /DWIN32 /D_WINDOWS /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/sweep
// stlport
// Win32BIGFileSystem, retail block 0x009CC280..0x009CDD5B, vtable VA 0x01143B40.

#include <stddef.h>
#include <string.h>
#include "ascii_string.h"
// These two string comparisons were header-inline in retail: the sort below has
// compareNoCase pasted in, and the map lookups know that compare cannot throw.
extern "C" __declspec(dllimport) int __cdecl _memicmp( const void *, const void *, unsigned int );

template <>
inline int StringBase<char>::compareNoCase( const StringBase<char> &other ) const
{
	int otherLength = other.getLength();
	const char *otherData = other.str();
	int thisLength = getLength();
	const char *thisData = str();
	int count = thisLength < otherLength ? thisLength : otherLength;
	int result = _memicmp( thisData, otherData, count );
	if( result != 0 )
		return result;
	return thisLength - otherLength;
}

template <>
inline int StringBase<char>::compare( const StringBase<char> &other ) const
{
	int otherLength = other.getLength();
	const char *otherData = other.str();
	int thisLength = getLength();
	const char *thisData = str();
	int count = thisLength < otherLength ? thisLength : otherLength;
	int result = memcmp( thisData, otherData, count );
	if( result != 0 )
		return result;
	return thisLength - otherLength;
}

template <typename T>
inline bool operator<( const StringBase<T> &left, const StringBase<T> &right )
{
	return left.compare( right ) < 0;
}

#include <map>
#include <set>
#include <vector>
#include <algorithm>

typedef char Char;
typedef int Int;
typedef bool Bool;
typedef unsigned int UnsignedInt;

inline AsciiString::AsciiString( const AsciiString &src, int start, int len ) : StringBase<char>( src, start, len ) {}

static inline Int swapHeaderInt( Int v )
{
	v = ((v & 0xFF) << 24) + ((v & 0xFF00) << 8) + ((v & 0xFF0000) >> 8) + ((v & 0xFF000000) >> 24);
	return v;
}

static inline UnsignedInt swapTableInt( UnsignedInt v )
{
	return ((v & 0xFF) << 24) + ((v & 0xFF00) << 8) + ((v & 0xFF0000) >> 8) + ((v & 0xFF000000) >> 24);
}

namespace rts
{
	template <class T> struct less_than_nocase
	{
		bool operator()( const T &a, const T &b ) const;
	};
}

// Retail 0x009CC280, the first body of this unit; nothing calls it.
void Rva009CC280Noop() {}

// One entry of a .big file's table: two numbers, high byte first, then the name.
inline UnsignedInt __cdecl Rva009CC290Swap( UnsignedInt v )
{
	UnsignedInt a = (v & 0xFF00) + (v << 16);
	a <<= 8;
	UnsignedInt hi = v >> 16;
	hi &= 0xFF;
	hi <<= 8;
	return a + hi + (v >> 24);
}

struct Rva009CC2C0Entry
{
	UnsignedInt swap009CC2C0() const { return Rva009CC290Swap( m_offset ); }
	UnsignedInt swap009CC2F0() const { return Rva009CC290Swap( m_size ); }
	char *field() { return m_name; }
	char *end() { return m_name + strlen( m_name ) + 1; }

	UnsignedInt m_offset;
	UnsignedInt m_size;
	char m_name[1];
};

// Nothing calls these out of line; retail kept its copies.
// ?forceRva009CC2C0Entry@@YAXPAURva009CC2C0Entry@@PAP81@BEIXZPAP81@AEPADXZPAP6AII@Z@Z absent-from-retail
void forceRva009CC2C0Entry( Rva009CC2C0Entry *entry, UnsignedInt (Rva009CC2C0Entry::**number)() const, char *(Rva009CC2C0Entry::**text)(), UnsignedInt (**word)( UnsignedInt ) )
{
	number[0] = &Rva009CC2C0Entry::swap009CC2C0;
	number[1] = &Rva009CC2C0Entry::swap009CC2F0;
	text[0] = &Rva009CC2C0Entry::field;
	text[1] = &Rva009CC2C0Entry::end;
	*word = &Rva009CC290Swap;
}

class ArchivedFileInfo
{
public:
	ArchivedFileInfo();

	void clear()
	{
		m_filename.clear();
		m_archiveFilename.clear();
		m_offset = 0;
		m_size = 0;
	}

	AsciiString m_filename;
	AsciiString m_archiveFilename;
	UnsignedInt m_offset;
	UnsignedInt m_size;
};

inline ArchivedFileInfo::ArchivedFileInfo()
{
	clear();
}

class File
{
public:
	enum { READ = 0x01, BINARY = 0x40 };

	virtual ~File();
	virtual Bool open( const Char *filename, Int access );
	virtual void close( void );
	virtual Int read( void *buffer, Int bytes );
};

class ArchiveFile
{
public:
	virtual ~ArchiveFile();
	virtual void A1();
	virtual void A2();
	virtual void A3();
	virtual void A4();
	virtual AsciiString getName( void );
	virtual void A6();
	virtual void A7();
	virtual void A8();
	virtual void setNameAndPath( const AsciiString &nameAndPath );

	void addFile( const AsciiString &path, const ArchivedFileInfo *info );
	void attachFile( File *file );
};

class Win32BIGFile : public ArchiveFile
{
public:
	Win32BIGFile();

private:
	char m_opaque[40];
};

typedef std::map<AsciiString, ArchiveFile *> ArchiveFileMap;
typedef std::set<AsciiString, rts::less_than_nocase<AsciiString> > FilenameList;

class LocalFileSystem
{
public:
	virtual ~LocalFileSystem();
	virtual void L1() = 0;
	virtual File *openFile( const Char *filename, Int access ) = 0;		// slot 2
	virtual void L3() = 0;
	virtual void L4() = 0;
	virtual void getFileListInDirectory( const AsciiString &currentDirectory, const AsciiString &originalDirectory, const AsciiString &searchName, FilenameList &filenameList, Bool searchSubdirectories ) const = 0;
};

extern LocalFileSystem *TheLocalFileSystem;
extern const char *g_Va012D9030;	///< -> "BIGF"
extern const char *g_Va012D9034;	///< -> "BIG4"

class ArchiveFileSystem
{
public:
	ArchiveFileSystem();
	virtual ~ArchiveFileSystem();
	virtual void init( void ) = 0;
	virtual ArchiveFile *openArchiveFile( const Char *filename ) = 0;
	virtual void closeArchiveFile( const Char *filename ) = 0;
	virtual void closeAllArchiveFiles( void ) = 0;
	// Overloads take their slots in reverse: two arguments 5, four arguments 6.
	virtual File *openFile( const Char *filename, Int access, Int offset, Int size );
	virtual File *openFile( const Char *filename, Int access );
	virtual void closeAllFiles( void ) = 0;
	virtual Bool doesFileExist( const Char *filename ) const;
	virtual Bool loadBigFilesFromDirectory( AsciiString dir, AsciiString fileMask, Bool overwrite ) = 0;

protected:
	virtual void loadIntoDirectoryTree( const ArchiveFile *archiveFile, const AsciiString &archiveFilename, Bool overwrite );

public:
	virtual void update( void ) = 0;
	virtual void reset( void ) = 0;
	virtual void postProcessLoad( void ) = 0;

protected:
	ArchiveFileMap m_archiveFileMap;	// +0x04
	char m_unidentified[0x18];
};

class Win32BIGFileSystem : public ArchiveFileSystem
{
public:
	Win32BIGFileSystem();
	virtual ~Win32BIGFileSystem();
	virtual void init( void );
	virtual ArchiveFile *openArchiveFile( const Char *filename );
	virtual void closeArchiveFile( const Char *filename );
	virtual void closeAllArchiveFiles( void );
	virtual void closeAllFiles( void );
	virtual Bool loadBigFilesFromDirectory( AsciiString dir, AsciiString fileMask, Bool overwrite );
	virtual void update( void );
	virtual void reset( void );
	virtual void postProcessLoad( void );
};

// The load order: names compare without case; two that both start with '_' go in reverse.
struct Rva009CCAC0Order
{
	bool operator()( const AsciiString &a, const AsciiString &b ) const
	{
		if( *a.str() == '_' && *b.str() == '_' )
			return a.compareNoCase( b ) > 0;
		return a.compareNoCase( b ) < 0;
	}
};

Win32BIGFileSystem::Win32BIGFileSystem()
{
}

Win32BIGFileSystem::~Win32BIGFileSystem()
{
}

void Win32BIGFileSystem::init( void )
{
	if( TheLocalFileSystem == NULL )
	{
		return;
	}

	loadBigFilesFromDirectory( "", "*.big", 0 );
}

void Win32BIGFileSystem::reset( void )
{
}

void Win32BIGFileSystem::update( void )
{
}

void Win32BIGFileSystem::postProcessLoad( void )
{
}

ArchiveFile *Win32BIGFileSystem::openArchiveFile( const Char *filename )
{
	File *fp = TheLocalFileSystem->openFile( filename, File::READ | File::BINARY );

	AsciiString archiveFileName;
	archiveFileName.StringBase<char>::set( filename, filename ? (int)strlen( filename ) : 0 );
	archiveFileName.toLower();

	ArchiveFile *archiveFile = new Win32BIGFile;
	archiveFile->setNameAndPath( AsciiString( filename ) );

	if (fp == NULL) {
		return NULL;
	}

	// The whole header is read before either tag is tested. A file with a wrong
	// header is still attached, without entries.
	char header[16];
	if (fp->read( header, 16 ) == 16 &&
		(strncmp( g_Va012D9030, header, 4 ) == 0 ||
		 strncmp( g_Va012D9034, header, 4 ) == 0))
	{
		ArchivedFileInfo fileInfo;

		// The last header word is the size of header and table together.
		UnsignedInt archiveFileSize = swapHeaderInt( *(Int *)(header + 12) );
		UnsignedInt numLittleFiles = swapHeaderInt( *(Int *)(header + 8) );

		char *table = new char[archiveFileSize];
		if (fp->read( table, archiveFileSize - 0x10 ) == archiveFileSize - 0x10)
		{
			// Each entry stores an offset, a size and a NUL-terminated name.
			char *p = table;
			for (UnsignedInt i = numLittleFiles; i != 0; --i)
			{
				fileInfo.m_archiveFilename.set( archiveFileName );
				fileInfo.m_offset = swapTableInt( *(UnsignedInt *)p );
				fileInfo.m_size   = swapTableInt( *(UnsignedInt *)(p + 4) );

				// Everything up to the last separator is the path.
				const char *name = p + 8;
				Int sep = (Int)strlen( name );
				while (sep >= 0 && name[sep] != '\\' && name[sep] != '/')
					--sep;

				const char *base = name + sep + 1;
				fileInfo.m_filename.StringBase<char>::set( base, base ? (int)strlen( base ) : 0 );
				fileInfo.m_filename.toLower();

				AsciiString path( AsciiString( name ), 0, sep + 1 );
				archiveFile->addFile( path, &fileInfo );

				p += (Int)strlen( name ) + 9;
			}
		}

		delete[] table;
	}

	archiveFile->attachFile( fp );

	return archiveFile;
}

void Win32BIGFileSystem::closeArchiveFile( const Char *filename )
{
	ArchiveFileMap::iterator it = m_archiveFileMap.find( filename );
	if( it == m_archiveFileMap.end() )
	{
		return;
	}

	delete it->second;
	m_archiveFileMap.erase( it );
}

void Win32BIGFileSystem::closeAllArchiveFiles( void )
{
	std::vector<AsciiString> names;

	ArchiveFileMap::iterator it = m_archiveFileMap.begin();
	while( it != m_archiveFileMap.end() )
	{
		names.push_back( it->second->getName() );
		++it;
	}

	std::vector<AsciiString>::iterator n = names.begin();
	while( n != names.end() )
	{
		closeArchiveFile( n->str() );
		++n;
	}
}

void Win32BIGFileSystem::closeAllFiles( void )
{
}

Bool Win32BIGFileSystem::loadBigFilesFromDirectory( AsciiString dir, AsciiString fileMask, Bool overwrite )
{
	FilenameList filenameList;
	TheLocalFileSystem->getFileListInDirectory( dir, AsciiString( "" ), fileMask, filenameList, true );

	std::vector<AsciiString> ordered;
	ordered.resize( filenameList.size() );
	std::copy( filenameList.begin(), filenameList.end(), ordered.begin() );
	std::sort( ordered.begin(), ordered.end(), Rva009CCAC0Order() );

	bool actuallyAdded = false;
	std::vector<AsciiString>::iterator it = ordered.begin();
	while( it != ordered.end() )
	{
		ArchiveFile *archiveFile = openArchiveFile( (*it).str() );
		if( archiveFile != NULL )
		{
			loadIntoDirectoryTree( archiveFile, *it, overwrite );

			ArchiveFileMap::iterator existing = m_archiveFileMap.find( *it );
			if( existing != m_archiveFileMap.end() )
			{
				delete existing->second;
			}

			m_archiveFileMap[(*it)] = archiveFile;
			actuallyAdded = true;
		}
		it++;
	}

	return actuallyAdded;
}
