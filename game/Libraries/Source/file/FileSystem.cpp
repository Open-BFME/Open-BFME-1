// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// FileSystem, retail block 0x009C85B0..0x009C8E50, one-slot vtable VA 0x011439F8.
// EA's path for this unit is Libraries/Source/file/FileSystem.cpp (WorldBuilder).

#include <string.h>
#include "ascii_string.h"

extern "C" __declspec(dllimport) int __cdecl sprintf(char *, const char *, ...);

class File;

namespace _STL
{
	template <class T> class allocator;
	template <class Key, class Compare, class Alloc> class set;
}

namespace rts
{
	template <class T> struct less_than_nocase;
}

typedef _STL::set<AsciiString, rts::less_than_nocase<AsciiString>, _STL::allocator<AsciiString> > FilenameList;

struct FileInfo
{
	int sizeHigh;
	int sizeLow;
	int timestampHigh;
	int timestampLow;
};

class LocalFileSystem
{
public:
	LocalFileSystem();
	virtual ~LocalFileSystem();
	virtual void init();
	virtual File *openFile( const char *filename, int access, int offset, int size );	// slot 3
	virtual File *openFile( const char *filename, int access );				// slot 2
	virtual bool doesFileExist( const char *filename ) const;
	virtual void getFileListInDirectory( const AsciiString &currentDirectory, const AsciiString &directory, const AsciiString &searchName, FilenameList &filenameList, bool searchSubdirectories ) const;
	virtual bool getFileInfo( const AsciiString &filename, FileInfo *fileInfo ) const;
	virtual bool createDirectory( AsciiString directory );
};

class Win32LocalFileSystem : public LocalFileSystem
{
public:
	Win32LocalFileSystem();
	virtual ~Win32LocalFileSystem();
};

class ArchiveFileSystem
{
public:
	ArchiveFileSystem();
	virtual ~ArchiveFileSystem();
	virtual void init();
	virtual void A2();
	virtual void A3();
	virtual void A4();
	virtual File *openFile( const char *filename, int access, int offset, int size );	// slot 6
	virtual File *openFile( const char *filename, int access );				// slot 5
	virtual void A5();
	virtual bool doesFileExist( const char *filename ) const;
	void getFileListInDirectory( const AsciiString &currentDirectory, const AsciiString &directory, const AsciiString &searchName, FilenameList &filenameList, bool searchSubdirectories ) const;
	bool getFileInfo( const AsciiString &filename, FileInfo *fileInfo ) const;

private:
	unsigned char m_unidentified[0x28];
};

class Win32BIGFileSystem : public ArchiveFileSystem
{
public:
	Win32BIGFileSystem();
	virtual ~Win32BIGFileSystem();
};

extern ArchiveFileSystem *TheArchiveFileSystem;
extern char g_rva00061DE0;		// search the archives after the local files

class FileSystem
{
public:
	FileSystem();
	virtual ~FileSystem();
	void init();
	File *openFile( const char *filename, int access );
	File *openFile( const char *filename, int access, int offset, int size );
	bool doesFileExist( const char *filename ) const;
	void getFileListInDirectory( const AsciiString &directory, const AsciiString &searchName, FilenameList &filenameList, bool searchSubdirectories ) const;
	bool getFileInfo( const AsciiString &filename, FileInfo *fileInfo ) const;
	bool createDirectory( AsciiString directory );
};

char g_0134C948[256];			// path buffer, no reader identified
char byte_134CA48[256];			// language directory, "Lang\\<language>"
FileSystem *TheFileSystem = NULL;
unsigned char g_Va0134CB4D = 0;		// no reader identified
char byte_134CB50[256];			// mod directory, ends in a separator
LocalFileSystem *TheLocalFileSystem = NULL;

// FileSystem's constructor (0x009C85B0), destructor (0x009C85C0) and deleting
// destructor (0x009C8740) belong here too. They install the table at VA 0x011439F8,
// but dir32_addresses.csv records ??_7FileSystem@@6B@ at 0x0109DF10, LocomotorStore's
// table, and only an owner-approved correction may move it. Until then they stay in
// TinyVfptrCtors.cpp, Rva009C85C0GlobalCleanup.cpp and BfmeConv1326.cpp. See
// targets/game/reverse/identity_evidence/file-library-filesystem.md.

void setPathWithSlash( const char *path )
{
	strcpy( byte_134CB50, path );
	int n = strlen( byte_134CB50 );
	if( n > 0 && byte_134CB50[n - 1] != '\\' && byte_134CB50[n - 1] != '/' )
		strcat( byte_134CB50, "\\" );
}

void __cdecl Rva009C8660Body( const char *source )
{
	strcpy( byte_134CA48, source );
}

void __cdecl Rva009C8680CopyGlobalString( const char *source )
{
	strcpy( g_0134C948, source );
}

void Rva009C8730SetFlag( void )
{
	g_Va0134CB4D = 1;
}

void FileSystem::init()
{
	TheLocalFileSystem = new Win32LocalFileSystem();
	TheArchiveFileSystem = new Win32BIGFileSystem();
	TheLocalFileSystem->init();
	TheArchiveFileSystem->init();
	if( !TheLocalFileSystem->doesFileExist( "shaders.big" ) )
		g_rva00061DE0 = 1;
}

// ?openFile@FileSystem@@QAEPAVFile@@PBDH@Z
File *FileSystem::openFile( const char *filename, int access )
{
	char languagePath[0x200];
	File *file = NULL;

	sprintf( languagePath, "%s\\%s", byte_134CA48, filename );

	if( byte_134CB50[0] )
	{
		AsciiString modPath( byte_134CB50 );
		modPath.StringBase<char>::concat(filename, filename ? (int)strlen(filename) : 0);
		file = TheLocalFileSystem->openFile( modPath.str(), access );
	}

	if( !g_rva00061DE0 && file == NULL && TheArchiveFileSystem )
	{
		if( !(access & 8) )
			file = TheArchiveFileSystem->openFile( languagePath, access );
		if( file == NULL )
			file = TheArchiveFileSystem->openFile( filename, access );
	}

	if( TheLocalFileSystem && file == NULL )
	{
		if( !(access & 2) )
			file = TheLocalFileSystem->openFile( languagePath, access );
		if( file == NULL )
			file = TheLocalFileSystem->openFile( filename, access );
	}

	if( g_rva00061DE0 && file == NULL && TheArchiveFileSystem )
	{
		if( !(access & 8) )
		{
			File *localizedArchiveFile = TheArchiveFileSystem->openFile( languagePath, access );
			if( localizedArchiveFile != NULL )
				return localizedArchiveFile;
		}
		return TheArchiveFileSystem->openFile( filename, access );
	}

	return file;
}

// ?openFile@FileSystem@@QAEPAVFile@@PBDHHH@Z
// BFME's wide form, retail 0x009C89F0, 445 bytes. Structurally the narrow one
// above with two more arguments threaded into every downstream call, and the
// calls go one slot further on: LocalFileSystem slot 3 rather than 2, and
// ArchiveFileSystem slot 6 rather than 5. The extra pair is offset and size:
// Win32BIGFile::openFile at 0x009CB5F0 adds offset to the archived entry and
// treats size 0 as "the whole entry"; the two-arg forwarders pass zeros.
File *FileSystem::openFile( const char *filename, int access, int offset, int size )
{
	char languagePath[0x200];
	File *file = NULL;

	sprintf( languagePath, "%s\\%s", byte_134CA48, filename );

	if( byte_134CB50[0] )
	{
		AsciiString modPath( byte_134CB50 );
		modPath.StringBase<char>::concat(filename, filename ? (int)strlen(filename) : 0);
		file = TheLocalFileSystem->openFile( modPath.str(), access, offset, size );
	}

	if( !g_rva00061DE0 && file == NULL && TheArchiveFileSystem )
	{
		if( !(access & 8) )
			file = TheArchiveFileSystem->openFile( languagePath, access, offset, size );
		if( file == NULL )
			file = TheArchiveFileSystem->openFile( filename, access, offset, size );
	}

	if( TheLocalFileSystem && file == NULL )
	{
		if( !(access & 2) )
			file = TheLocalFileSystem->openFile( languagePath, access, offset, size );
		if( file == NULL )
			file = TheLocalFileSystem->openFile( filename, access, offset, size );
	}

	// Note the test order: the wide form checks TheArchiveFileSystem before
	// file == NULL, where the narrow one above does it the other way round.
	if( g_rva00061DE0 && TheArchiveFileSystem && file == NULL )
	{
		if( !(access & 8) )
		{
			File *localizedArchiveFile = TheArchiveFileSystem->openFile( languagePath, access, offset, size );
			if( localizedArchiveFile != NULL )
				return localizedArchiveFile;
		}
		return TheArchiveFileSystem->openFile( filename, access, offset, size );
	}

	return file;
}

bool FileSystem::doesFileExist(const char *filename) const
{
	char buf[0x200];
	sprintf(buf, "%s\\%s", byte_134CA48, filename);
	if (TheArchiveFileSystem->doesFileExist(buf))
		return true;
	if (TheArchiveFileSystem->doesFileExist(filename))
		return true;
	if (TheLocalFileSystem->doesFileExist(buf))
		return true;
	if (TheLocalFileSystem->doesFileExist(filename))
		return true;
	return false;
}

void FileSystem::getFileListInDirectory( const AsciiString &directory, const AsciiString &searchName, FilenameList &filenameList, bool searchSubdirectories ) const
{
	TheLocalFileSystem->getFileListInDirectory( AsciiString( "" ), directory, searchName, filenameList, searchSubdirectories );
	TheArchiveFileSystem->getFileListInDirectory( AsciiString( "" ), directory, searchName, filenameList, searchSubdirectories );
}

bool FileSystem::getFileInfo( const AsciiString &filename, FileInfo *fileInfo ) const
{
	char languagePath[0x200];

	if( fileInfo == NULL )
		return false;
	memset( fileInfo, 0, sizeof( *fileInfo ) );
	sprintf( languagePath, "%s\\%s", byte_134CA48, filename.str() );
	if( TheLocalFileSystem->getFileInfo( AsciiString( languagePath ), fileInfo ) )
		return true;
	if( TheLocalFileSystem->getFileInfo( filename, fileInfo ) )
		return true;
	if( TheArchiveFileSystem->getFileInfo( AsciiString( languagePath ), fileInfo ) )
		return true;
	return TheArchiveFileSystem->getFileInfo( filename, fileInfo ) ? true : false;
}

bool FileSystem::createDirectory( AsciiString directory )
{
	if( TheLocalFileSystem != NULL )
		return TheLocalFileSystem->createDirectory( directory );
	return false;
}
