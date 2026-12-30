// cl: /DNDEBUG /DWIN32 /D_WINDOWS /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/sweep
// stlport
// ArchiveFile, retail block 0x009CE560..0x009D129E, vtable VA 0x01143BC4. WorldBuilder names no
// file for this class; it is kept with the file library, where retail places it.

#include <stddef.h>
#include <string.h>
extern "C" __declspec(dllimport) int __cdecl tolower( int c );
#include "ascii_string.h"
// These two string comparisons were header-inline in retail.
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

typedef char Char;
typedef int Int;
typedef bool Bool;
typedef unsigned int UnsignedInt;

namespace rts
{
	template <class T> struct less_than_nocase
	{
		bool operator()( const T &a, const T &b ) const { return a.compareNoCase( b ) < 0; }
	};
}

class ArchivedFileInfo
{
public:
	AsciiString m_filename;
	AsciiString m_archiveFilename;
	UnsignedInt m_offset;
	UnsignedInt m_size;

	ArchivedFileInfo() { clear(); }

	void clear()
	{
		m_filename.clear();
		m_archiveFilename.clear();
		m_offset = 0;
		m_size = 0;
	}
};

class DetailedArchivedDirectoryInfo;

typedef std::map<AsciiString, DetailedArchivedDirectoryInfo> DetailedArchivedDirectoryInfoMap;
typedef std::map<AsciiString, ArchivedFileInfo> ArchivedFileInfoMap;
typedef std::set<AsciiString, rts::less_than_nocase<AsciiString> > FilenameList;

class DetailedArchivedDirectoryInfo
{
public:
	AsciiString m_directoryName;
	DetailedArchivedDirectoryInfoMap m_directories;
	ArchivedFileInfoMap m_files;

	void clear()
	{
		m_directoryName.clear();
		m_directories.clear();
		m_files.clear();
	}
};

class File
{
public:
	virtual ~File();
	virtual Bool open( const Char *filename, Int access );
	virtual void close( void );
};

struct FileInfo;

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

	void attachFile( File *file );
	void addFile( const AsciiString &path, const ArchivedFileInfo *fileInfo );
	void getFileListInDirectory( const AsciiString &currentDirectory, const AsciiString &originalDirectory, const AsciiString &searchName, FilenameList &filenameList, Bool searchSubdirectories ) const;
	void getFileListInDirectory( const DetailedArchivedDirectoryInfo *dirInfo, const AsciiString &currentDirectory, const AsciiString &searchName, FilenameList &filenameList, Bool searchSubdirectories ) const;

protected:
	const ArchivedFileInfo *getArchivedFileInfo( const AsciiString &filename ) const;

	File *m_file;					// +0x04
	DetailedArchivedDirectoryInfo m_rootDirectory;	// +0x08
};

static inline void appendString( AsciiString &s, const AsciiString &v ) { s.StringBase<char>::concat( v.str(), v.getLength() ); }
static inline void appendChar( AsciiString &s, char c ) { s.StringBase<char>::concat( &c, 1 ); }
static inline Bool endsWith( const AsciiString &s, const char *v, int len ) { return static_cast<const StringBase<char> &>( s ).endsWith( v, len ); }
static inline const char *findChar( const AsciiString &s, char c )
{
	const char *p = s.str();
	const char *end = p + s.getLength();
	for( ; p != end; ++p )
		if( *p == c )
			return p;
	return NULL;
}

Bool SearchStringMatches(AsciiString str, AsciiString searchString)
{
	if (str.getLength() == 0) {
		if (searchString.getLength() == 0) {
			return true;
		}
		return false;
	}
	if (searchString.getLength() == 0) {
		return false;
	}

	const char *c1 = str.str();
	const char *c2 = searchString.str();

	while ((tolower(*c1) == tolower(*c2)) || (*c2 == '?') || (*c2 == '*')) {
		if ((tolower(*c1) == tolower(*c2)) || (*c2 == '?')) {
			++c1;
			++c2;
		} else if (*c2 == '*') {
			++c2;
			if (*c2 == 0) {
				return true;
			}
			while (*c1 != 0) {
				if (SearchStringMatches(AsciiString(c1), AsciiString(c2))) {
					return true;
				}
				++c1;
			}
		}
		if (*c1 == 0) {
			if (*c2 == 0) {
				return true;
			}
			return false;
		}
		if (*c2 == 0) {
			return false;
		}
	}
	return false;
}

ArchiveFile::ArchiveFile() : m_file( NULL )
{
	m_rootDirectory.clear();
}

ArchiveFile::~ArchiveFile()
{
	if( m_file != NULL )
	{
		m_file->close();
		m_file = NULL;
	}
}

void ArchiveFile::attachFile( File *file )
{
	if( m_file != NULL )
	{
		m_file->close();
		m_file = NULL;
	}

	m_file = file;
}

void ArchiveFile::addFile( const AsciiString &path, const ArchivedFileInfo *fileInfo )
{
	AsciiString temp;
	temp = path;
	temp.toLower();
	AsciiString token;
	AsciiString debugpath;

	DetailedArchivedDirectoryInfo *dirInfo = &m_rootDirectory;

	temp.nextToken( &token, "\\/" );

	while( token.getLength() > 0 )
	{
		if( dirInfo->m_directories.find( token ) == dirInfo->m_directories.end() )
		{
			dirInfo->m_directories[token].clear();
			dirInfo->m_directories[token].m_directoryName = token;
		}

		dirInfo = &(dirInfo->m_directories[token]);
		temp.nextToken( &token, "\\/" );
	}

	dirInfo->m_files[fileInfo->m_filename] = *fileInfo;
}

const ArchivedFileInfo *ArchiveFile::getArchivedFileInfo( const AsciiString &filename ) const
{
	AsciiString path;
	path = filename;
	path.toLower();
	AsciiString token;

	const DetailedArchivedDirectoryInfo *dirInfo = &m_rootDirectory;

	path.nextToken( &token, "\\/" );

	while( (findChar( token, '.' ) == NULL) || (findChar( path, '.' ) != NULL) )
	{
		DetailedArchivedDirectoryInfoMap::const_iterator it = dirInfo->m_directories.find( token );
		if( it != dirInfo->m_directories.end() )
		{
			dirInfo = &it->second;
		}
		else
		{
			return NULL;
		}

		path.nextToken( &token, "\\/" );
	}

	ArchivedFileInfoMap::const_iterator it = dirInfo->m_files.find( token );
	if( it != dirInfo->m_files.end() )
	{
		return &it->second;
	}
	else
	{
		return NULL;
	}
}

void ArchiveFile::getFileListInDirectory( const AsciiString &currentDirectory, const AsciiString &originalDirectory, const AsciiString &searchName, FilenameList &filenameList, Bool searchSubdirectories ) const
{
	AsciiString searchDir;
	const DetailedArchivedDirectoryInfo *dirInfo = &m_rootDirectory;

	searchDir = originalDirectory;
	searchDir.toLower();
	AsciiString token;

	searchDir.nextToken( &token, "\\/" );

	while( token.getLength() > 0 )
	{
		DetailedArchivedDirectoryInfoMap::const_iterator it = dirInfo->m_directories.find( token );
		if( it != dirInfo->m_directories.end() )
		{
			dirInfo = &it->second;
		}
		else
		{
			return;
		}

		searchDir.nextToken( &token, "\\/" );
	}

	getFileListInDirectory( dirInfo, originalDirectory, searchName, filenameList, searchSubdirectories );
}

void ArchiveFile::getFileListInDirectory( const DetailedArchivedDirectoryInfo *dirInfo, const AsciiString &currentDirectory, const AsciiString &searchName, FilenameList &filenameList, Bool searchSubdirectories ) const
{
	DetailedArchivedDirectoryInfoMap::const_iterator diriter = dirInfo->m_directories.begin();
	while( diriter != dirInfo->m_directories.end() )
	{
		const DetailedArchivedDirectoryInfo *tempDirInfo = &(diriter->second);
		AsciiString tempdirname;
		tempdirname = currentDirectory;
		if( (tempdirname.getLength() > 0) && (!endsWith( tempdirname, "\\", 1 )) && (!endsWith( tempdirname, "/", 1 )) )
		{
			appendChar( tempdirname, '\\' );
		}
		appendString( tempdirname, tempDirInfo->m_directoryName );
		getFileListInDirectory( tempDirInfo, tempdirname, searchName, filenameList, searchSubdirectories );
		diriter++;
	}

	ArchivedFileInfoMap::const_iterator fileiter = dirInfo->m_files.begin();
	while( fileiter != dirInfo->m_files.end() )
	{
		if( SearchStringMatches( fileiter->second.m_filename, searchName ) )
		{
			AsciiString tempfilename;
			tempfilename = currentDirectory;
			if( (tempfilename.getLength() > 0) && (!endsWith( tempfilename, "\\", 1 )) && (!endsWith( tempfilename, "/", 1 )) )
			{
				appendChar( tempfilename, '\\' );
			}
			appendString( tempfilename, fileiter->second.m_filename );
			if( filenameList.find( tempfilename ) == filenameList.end() )
			{
				filenameList.insert( tempfilename );
			}
		}
		fileiter++;
	}
}
