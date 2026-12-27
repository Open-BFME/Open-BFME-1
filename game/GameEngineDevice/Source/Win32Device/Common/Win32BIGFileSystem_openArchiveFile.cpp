// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/sweep
//
// Win32BIGFileSystem::openArchiveFile, 0x009CC710: opens a BIG archive and adds
// its table of files. Zero Hour reads the table entry by entry; BFME reads the
// 16-byte header and then the whole table at once, and accepts two tags.

#include <stddef.h>
#include <string.h>
#include "string_base.h"

extern void * __cdecl operator new[](size_t size);
extern void __cdecl operator delete[](void *p);

typedef char Char;
typedef int Int;
typedef bool Bool;
typedef unsigned int UnsignedInt;

#include "ascii_string.h"

inline AsciiString::AsciiString(const AsciiString &src, int start, int len) : StringBase<char>(src, start, len) {}

// The archive's numbers are big-endian. The header's two go through the signed
// version, the table's through the unsigned one.
static inline Int swapHeaderInt( Int v )
{
	v = ((v & 0xFF) << 24) + ((v & 0xFF00) << 8) + ((v & 0xFF0000) >> 8) + ((v & 0xFF000000) >> 24);
	return v;
}

static inline UnsignedInt swapTableInt( UnsignedInt v )
{
	return ((v & 0xFF) << 24) + ((v & 0xFF00) << 8) + ((v & 0xFF0000) >> 8) + ((v & 0xFF000000) >> 24);
}


class ArchivedFileInfo
{ public:
	AsciiString m_filename;
	AsciiString m_archiveFilename;
	UnsignedInt m_offset;
	UnsignedInt m_size;

	ArchivedFileInfo();
};

class ArchiveFile
{
public:
	virtual ~ArchiveFile();
	virtual void A1();
	virtual void A2();
	virtual void A3();
	virtual void A4();
	virtual void A5();
	virtual void A6();
	virtual void A7();
	virtual void A8();
	virtual void setNameAndPath( const AsciiString &nameAndPath );

	void addFile( const AsciiString &path, const ArchivedFileInfo *info );
	void attachFile( class File *file );
};

class Win32BIGFile : public ArchiveFile
{
public:
	Win32BIGFile();

private:
	char m_opaque[40];
};

class File
{
public:
	enum { READ = 0x01, BINARY = 0x40 };
	virtual ~File();
	virtual Bool open( const Char *filename, Int access );
	virtual void close( void );
	virtual Int read( void *buffer, Int bytes );
};

class LocalFileSystem
{
public:
	virtual ~LocalFileSystem();
	virtual void L1() = 0;
	virtual File *openFile( const Char *filename, Int access ) = 0;
};

extern LocalFileSystem *TheLocalFileSystem;

extern const char *g_Va012D9030;	///< -> "BIGF"
extern const char *g_Va012D9034;	///< -> "BIG4"

class Win32BIGFileSystem
{
public:
	virtual ~Win32BIGFileSystem();
	virtual void init( void );
	virtual ArchiveFile *openArchiveFile( const Char *filename );
};

ArchiveFile *Win32BIGFileSystem::openArchiveFile( const Char *filename )
{
	File *fp = TheLocalFileSystem->openFile( filename, File::READ | File::BINARY );

	AsciiString archiveFileName;
	archiveFileName.StringBase<char>::set( filename, filename ? (int)strlen( filename ) : 0 );
	archiveFileName.toLower();

	ArchiveFile *archiveFile = (ArchiveFile *)new Win32BIGFile;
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
