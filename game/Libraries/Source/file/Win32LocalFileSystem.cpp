// cl: /DNDEBUG /DWIN32 /D_WINDOWS /D_STLP_USE_STATIC_LIB /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Win32LocalFileSystem, retail block 0x009CDD70..0x009CE55E, vtable VA 0x01143B98. WorldBuilder
// names no file for this class; it is kept with the file library, where retail places it.

#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <io.h>
#include <set>
#include "ascii_string.h"

typedef char Char;
typedef int Int;
typedef bool Bool;

namespace rts
{
	template <class T> struct less_than_nocase
	{
		bool operator()( const T &a, const T &b ) const { return a.compareNoCase( b ) < 0; }
	};
}

typedef std::set<AsciiString, rts::less_than_nocase<AsciiString> > FilenameList;

struct FileInfo
{
	Int sizeHigh;
	Int sizeLow;
	Int timestampHigh;
	Int timestampLow;
};

class File
{
public:
	enum { WRITE = 2 };
	enum seekMode { START, CURRENT, END };

	virtual ~File();
	virtual Bool open( const Char *filename, Int access );
	virtual void close();
	virtual Int read( void *buffer, Int bytes );
	virtual Int write( const void *buffer, Int bytes );
	virtual Int seek( Int bytes, seekMode mode );

	void deleteOnClose() { m_deleteOnClose = true; }

protected:
	void *m_nameStr;
	Int m_access;
	Bool m_open;
	Bool m_deleteOnClose;
	void *m_mutex;
};

class Win32LocalFile : public File
{
public:
	Win32LocalFile();

private:
	HANDLE m_handle;
};

class LocalFileSystem
{
public:
	virtual ~LocalFileSystem() {}
	virtual void init() = 0;
	// Overloads take their slots in reverse: two arguments 2, four arguments 3.
	virtual File *openFile( const Char *filename, Int access, Int offset, Int size ) = 0;
	virtual File *openFile( const Char *filename, Int access ) = 0;
	virtual Bool doesFileExist( const Char *filename ) const = 0;
	virtual void getFileListInDirectory( const AsciiString &currentDirectory, const AsciiString &originalDirectory, const AsciiString &searchName, FilenameList &filenameList, Bool searchSubdirectories ) const = 0;
	virtual Bool getFileInfo( const AsciiString &filename, FileInfo *fileInfo ) const = 0;
	virtual Bool createDirectory( AsciiString directory ) = 0;
};

class Win32LocalFileSystem : public LocalFileSystem
{
public:
	Win32LocalFileSystem();
	virtual ~Win32LocalFileSystem();
	virtual void init();
	virtual File *openFile( const Char *filename, Int access, Int offset, Int size );
	virtual File *openFile( const Char *filename, Int access );
	virtual Bool doesFileExist( const Char *filename ) const;
	virtual void getFileListInDirectory( const AsciiString &currentDirectory, const AsciiString &originalDirectory, const AsciiString &searchName, FilenameList &filenameList, Bool searchSubdirectories ) const;
	virtual Bool getFileInfo( const AsciiString &filename, FileInfo *fileInfo ) const;
	virtual Bool createDirectory( AsciiString directory );
	virtual void reset();				// slot 8
	virtual void update();				// slot 9
};

static inline Int bfmeLength( const AsciiString &str ) { return str.getLength(); }
static inline const char *bfmeStr( const AsciiString &str ) { return str.str(); }
static inline void bfmeSet( AsciiString &s, const char *v ) { s.StringBase<char>::set( v, v ? (int)strlen( v ) : 0 ); }
static inline void bfmeConcat( AsciiString &s, const AsciiString &v ) { s.StringBase<char>::concat( v.str(), v.getLength() ); }
static inline void bfmeConcat( AsciiString &s, const char *v ) { s.StringBase<char>::concat( v, v ? (int)strlen( v ) : 0 ); }
static inline void bfmeConcat( AsciiString &s, char c ) { s.StringBase<char>::concat( &c, 1 ); }
static inline const char *bfmeFind( const AsciiString &str, char c )
{
	const char *p = str.str();
	const char *end = p + str.getLength();
	for( ; p != end; ++p )
		if( *p == c )
			return p;
	return NULL;
}

Win32LocalFileSystem::Win32LocalFileSystem()
{
}

Win32LocalFileSystem::~Win32LocalFileSystem()
{
}

void Win32LocalFileSystem::update()
{
}

void Win32LocalFileSystem::init()
{
}

void Win32LocalFileSystem::reset()
{
}

File *Win32LocalFileSystem::openFile( const Char *filename, Int access )
{
	return openFile( filename, access, 0, 0 );
}

Bool Win32LocalFileSystem::doesFileExist( const Char *filename ) const
{
	if( _access( filename, 0 ) == 0 )
	{
		return TRUE;
	}
	return FALSE;
}

Bool Win32LocalFileSystem::getFileInfo( const AsciiString &filename, FileInfo *fileInfo ) const
{
	WIN32_FIND_DATA findData;
	HANDLE findHandle = NULL;
	findHandle = FindFirstFile( filename.str(), &findData );

	if( findHandle == INVALID_HANDLE_VALUE )
	{
		return FALSE;
	}

	fileInfo->timestampHigh = findData.ftLastWriteTime.dwHighDateTime;
	fileInfo->timestampLow = findData.ftLastWriteTime.dwLowDateTime;
	fileInfo->sizeHigh = findData.nFileSizeHigh;
	fileInfo->sizeLow = findData.nFileSizeLow;

	FindClose( findHandle );

	return TRUE;
}

Bool Win32LocalFileSystem::createDirectory( AsciiString directory )
{
	if( (directory.getLength() > 0) && (directory.getLength() < _MAX_DIR) )
	{
		return (CreateDirectory( directory.str(), NULL ) != 0);
	}
	return FALSE;
}

File *Win32LocalFileSystem::openFile(const Char *filename, Int access, Int offset, Int size)
{
	if (strlen(filename) <= 0)
		return NULL;

	Win32LocalFile *file = new Win32LocalFile;

	if (access & File::WRITE) {
		AsciiString string;
		bfmeSet(string, filename);
		AsciiString token;
		AsciiString dirName;
		string.StringBase<char>::nextToken(&token, "\\/");
		dirName = token;
		while ((bfmeFind(token, '.') == NULL) || (bfmeFind(string, '.') != NULL)) {
			createDirectory(dirName);
			string.StringBase<char>::nextToken(&token, "\\/");
			bfmeConcat(dirName, '\\');
			bfmeConcat(dirName, token);
		}
	}

	if (file->open(filename, access) == 0) {
		file->close();
		delete file;
		file = NULL;
	} else {
		file->deleteOnClose();
		if (offset != 0)
			file->seek(offset, File::CURRENT);
	}
	return file;
}

void Win32LocalFileSystem::getFileListInDirectory(const AsciiString& currentDirectory, const AsciiString& originalDirectory, const AsciiString& searchName, FilenameList & filenameList, Bool searchSubdirectories) const
{
	HANDLE fileHandle = NULL;
	WIN32_FIND_DATA findData;

	char search[_MAX_PATH];
	AsciiString asciisearch;
	asciisearch = originalDirectory;
	bfmeConcat(asciisearch, currentDirectory);
	bfmeConcat(asciisearch, searchName);
	strcpy(search, bfmeStr(asciisearch));

	Bool done = FALSE;

	fileHandle = FindFirstFile(search, &findData);
	done = (fileHandle == INVALID_HANDLE_VALUE);

	while (!done)	{
		if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
				(strcmp(findData.cFileName, ".") && strcmp(findData.cFileName, ".."))) {
			// if we haven't already, add this filename to the list.
				// a stl set should only allow one copy of each filename
				AsciiString newFilename;
				newFilename = originalDirectory;
				bfmeConcat(newFilename, currentDirectory);
				bfmeConcat(newFilename, findData.cFileName);
				if (filenameList.find(newFilename) == filenameList.end()) {
					filenameList.insert(newFilename);
				}
		}

		done = (FindNextFile(fileHandle, &findData) == 0);
	}
	FindClose(fileHandle);

	if (searchSubdirectories) {
		AsciiString subdirsearch;
		subdirsearch = originalDirectory;
		bfmeConcat(subdirsearch, currentDirectory);
		bfmeConcat(subdirsearch, "*.");
		fileHandle = FindFirstFile(bfmeStr(subdirsearch), &findData);
		done = fileHandle == INVALID_HANDLE_VALUE;

		while (!done) {
			if ((findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
					(strcmp(findData.cFileName, ".") && strcmp(findData.cFileName, ".."))) {

					AsciiString tempsearchstr;
					bfmeConcat(tempsearchstr, currentDirectory);
					bfmeConcat(tempsearchstr, findData.cFileName);
					bfmeConcat(tempsearchstr, '\\');
					
					// recursively add files in subdirectories if required.
					getFileListInDirectory(tempsearchstr, originalDirectory, searchName, filenameList, searchSubdirectories);
			}

			done = (FindNextFile(fileHandle, &findData) == 0);
		}

		FindClose(fileHandle);
	}
}
