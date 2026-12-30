// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/sweep
// Win32BIGFile, retail block 0x009D1490..0x009D1922, vtable VA 0x01143BE8. WorldBuilder names
// no file for this class; it is kept with the file library, where retail places it.

#include <string.h>
#include "ascii_string.h"

typedef char Char;
typedef int Int;
typedef bool Bool;
typedef unsigned int UnsignedInt;

// setNameAndPath has this one-argument set pasted in.
template <>
inline void StringBase<char>::set( const char *str )
{
	set( str, str ? strlen( str ) : 0 );
}

// What a compressed entry starts with: 0x15FB, then the unpacked size, high byte first.
struct CompressionHeader
{
	unsigned char magic[2];
	unsigned char size[4];
};

struct FileInfo
{
	UnsignedInt sizeHigh;
	UnsignedInt sizeLow;
	UnsignedInt timestampHigh;
	UnsignedInt timestampLow;
};

class ArchivedFileInfo
{
public:
	AsciiString m_filename;
	AsciiString m_archiveFilename;
	UnsignedInt m_offset;
	UnsignedInt m_size;
};

class File
{
public:
	enum { READ = 0x01, WRITE = 0x02, TEXT = 0x20, BINARY = 0x40, STREAMING = 0x100 };
	enum seekMode { START, CURRENT, END };

	virtual ~File();
	virtual Bool open( const Char *filename, Int access );
	virtual void close( void );
	virtual Int read( void *buffer, Int bytes );
	virtual Int write( const void *buffer, Int bytes );
	virtual Int seek( Int bytes, seekMode mode );
	virtual void nextLine( Char *buf, Int bufSize );
	virtual Bool scanInt( Int &newInt );
	virtual Bool scanReal( float &newReal );
	virtual Bool scanString( AsciiString &newString );
	virtual Bool print( const Char *format, ... );
	virtual Int size( void );
	virtual Int position( void );
	virtual Char *readEntireAndClose( void );
	virtual File *convertToRAMFile( void );
	virtual void lock( void );
	virtual void unlock( void );

	const AsciiString &getName( void ) const { return m_nameStr; }
	void deleteOnClose( void ) { m_deleteOnClose = true; }

protected:
	AsciiString m_nameStr;		// +0x04
	Int m_access;			// +0x08
	Bool m_open;			// +0x0c
	Bool m_deleteOnClose;		// +0x0d
	void *m_mutex;			// +0x10
};

class RAMFile : public File
{
public:
	RAMFile();
	virtual Bool open( File *file );
	virtual Bool openFromArchive( File *archiveFile, const AsciiString &filename, Int offset, Int size );
	virtual Bool copyDataToFile( File *localFile );

protected:
	Char *m_data;
	Int m_pos;
	Int m_size;
};

class StreamingArchiveFile : public RAMFile
{
public:
	StreamingArchiveFile();

protected:
	File *m_file;
	Int m_startingPos;
	Int m_curPos;
};

class LocalFileSystem
{
public:
	virtual ~LocalFileSystem();
	virtual void init( void );
	// Overloads take their slots in reverse: two arguments 2, four arguments 3.
	virtual File *openFile( const Char *filename, Int access, Int offset, Int size );
	virtual File *openFile( const Char *filename, Int access );
	virtual Bool doesFileExist( const Char *filename ) const;
	virtual void getFileListInDirectory( void ) const;	// arguments not needed here
	virtual Bool getFileInfo( const AsciiString &filename, FileInfo *fileInfo ) const;
};

extern LocalFileSystem *TheLocalFileSystem;

class ArchiveFile
{
public:
	ArchiveFile();
	virtual ~ArchiveFile();
	virtual Bool getFileInfo( const AsciiString &filename, FileInfo *fileInfo ) const = 0;
	virtual File *openFile( const Char *filename, Int access, Int offset, Int size ) = 0;
	virtual File *openFile( const Char *filename, Int access ) = 0;
	virtual void closeAllFiles( void ) = 0;
	virtual AsciiString getName( void ) = 0;
	virtual AsciiString getPath( void ) = 0;
	virtual void setSearchPriority( Int newPriority ) = 0;
	virtual void close( void ) = 0;
	virtual void setNameAndPath( const AsciiString &filename ) = 0;

protected:
	const ArchivedFileInfo *getArchivedFileInfo( const AsciiString &filename ) const;

	File *m_file;			// +0x04
	char m_rootDirectory[0x1c];	// +0x08, the directory tree
};

class Win32BIGFile : public ArchiveFile
{
public:
	Win32BIGFile();
	virtual ~Win32BIGFile();
	virtual Bool getFileInfo( const AsciiString &filename, FileInfo *fileInfo ) const;
	virtual File *openFile( const Char *filename, Int access, Int entryOffset, Int lengthOverride );
	virtual File *openFile( const Char *filename, Int access );
	virtual void closeAllFiles( void );
	virtual AsciiString getName( void );
	virtual AsciiString getPath( void );
	virtual void setSearchPriority( Int newPriority );
	virtual void close( void );
	virtual void setNameAndPath( const AsciiString &filename );

protected:
	AsciiString m_name;		// +0x24
	AsciiString m_path;		// +0x28
};

Win32BIGFile::Win32BIGFile()
{
}

Win32BIGFile::~Win32BIGFile()
{
}

File *Win32BIGFile::openFile( const Char *filename, Int access )
{
	return openFile( filename, access, 0, 0 );
}

File *Win32BIGFile::openFile( const Char *filename, Int access, Int entryOffset, Int lengthOverride )
{
	setNameAndPath( AsciiString( filename ) );

	const ArchivedFileInfo *archivedFileInfo = getArchivedFileInfo( AsciiString( filename ) );

	if( archivedFileInfo == 0 )
	{
		return 0;
	}

	RAMFile *entryFile;

	if( access & File::STREAMING )
	{
		entryFile = new StreamingArchiveFile;
	}
	else
	{
		entryFile = new RAMFile;
	}

	entryFile->deleteOnClose();

	m_file->lock();

	Int readLength = lengthOverride;
	if( readLength == 0 )
	{
		readLength = archivedFileInfo->m_size;
	}

	if( entryFile->openFromArchive( m_file, archivedFileInfo->m_filename, archivedFileInfo->m_offset + entryOffset, readLength ) == false )
	{
		m_file->unlock();
		entryFile->close();
		return 0;
	}

	m_file->unlock();

	if( (access & File::WRITE) == 0 )
	{
		return entryFile;
	}

	// Whoever asked for write access gets a copy on the local disk instead.
	File *localFile = TheLocalFileSystem->openFile( filename, access );
	if( localFile != 0 )
	{
		entryFile->copyDataToFile( localFile );
	}

	entryFile->close();

	return localFile;
}

void Win32BIGFile::closeAllFiles( void )
{
}

void Win32BIGFile::setSearchPriority( Int newPriority )
{
}

void Win32BIGFile::close( void )
{
}

AsciiString Win32BIGFile::getName( void )
{
	return m_name;
}

AsciiString Win32BIGFile::getPath( void )
{
	return m_path;
}

void Win32BIGFile::setNameAndPath( const AsciiString &filename )
{
	char buffer[0x8000];

	const char *str = filename.str();
	const char *token = strrchr( str, '\\' );

	if( token != 0 )
	{
		// The reference is load bearing, not style: naming m_name once makes MSVC
		// hoist its address into a callee-saved register ahead of the inlined
		// strlen, which is what costs the register that forces `this` onto the
		// stack and grows the frame by the four bytes retail's chkstk asks for.
		// Writing m_name.StringBase<char>::set(...) twice instead recomputes the address after the
		// strlen, needs no spill, and allocates four bytes less.
		AsciiString &name = m_name;

		name.StringBase<char>::set( token + 1 );

		strcpy( buffer, str );
		buffer[token - str - 1] = 0;

		m_path.StringBase<char>::set( name );
	}
	else
	{
		m_name.StringBase<char>::set( filename );
		m_path.StringBase<char>::set( ".", 1 );
	}
}

Bool Win32BIGFile::getFileInfo( const AsciiString &filename, FileInfo *fileInfo ) const
{
	const ArchivedFileInfo *archivedFileInfo = getArchivedFileInfo( filename );

	if( archivedFileInfo == 0 )
	{
		return false;
	}

	TheLocalFileSystem->getFileInfo( AsciiString( m_file->getName().str() ), fileInfo );

	// The size cannot exceed a .big's own, so the high word is always zero.
	fileInfo->sizeHigh = 0;
	fileInfo->sizeLow = archivedFileInfo->m_size;

	m_file->seek( archivedFileInfo->m_offset, File::START );

	CompressionHeader header;
	if( m_file->read( &header, sizeof( header ) ) == sizeof( header ) )
	{
		if( ((header.magic[0] << 8) | header.magic[1]) == 0x15FB )
		{
			// Written as a loop, not four unrolled ors: MSVC unrolls it two
			// iterations at a time and that is what pairs the byte loads. Any
			// hand-unrolled spelling of the same value -- including the one that
			// parenthesises the halves exactly the way the target computes them --
			// schedules the third byte's load early and loses the pairing.
			Int uncompressedSize = 0;
			for( Int sizeByteIndex = 0; sizeByteIndex < 4; sizeByteIndex++ )
			{
				uncompressedSize = (uncompressedSize << 8) | header.size[sizeByteIndex];
			}
			if( uncompressedSize > 0 )
			{
				fileInfo->sizeLow = uncompressedSize;
			}
		}
	}

	return true;
}
