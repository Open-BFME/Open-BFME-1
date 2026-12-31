// cl: /DNDEBUG /DWIN32 /D_WINDOWS /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/sweep
// stlport
// ArchiveFileSystem, retail block 0x009C9510..0x009CB071, vtable VA 0x01143A08. WorldBuilder
// names no file for this class; it is kept with the file library, where retail places it.

#include <stddef.h>
#include <string.h>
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

class ArchivedDirectoryInfo;

typedef std::map<AsciiString, ArchivedDirectoryInfo> ArchivedDirectoryInfoMap;
typedef std::map<AsciiString, AsciiString> ArchivedFileLocationMap;	// file name, archive name
typedef std::set<AsciiString, rts::less_than_nocase<AsciiString> > FilenameList;

class ArchivedDirectoryInfo
{
public:
	AsciiString m_directoryName;
	ArchivedDirectoryInfoMap m_directories;
	ArchivedFileLocationMap m_files;

	void clear()
	{
		m_directoryName.clear();
		m_directories.clear();
		m_files.clear();
	}
};

class File;
struct FileInfo;

class ArchiveFile
{
public:
	virtual ~ArchiveFile();
	virtual Bool getFileInfo( const AsciiString &filename, FileInfo *fileInfo ) const = 0;
	// Overloads take their slots in reverse: two arguments 2, four arguments 3.
	virtual File *openFile( const Char *filename, Int access, Int offset, Int size ) = 0;
	virtual File *openFile( const Char *filename, Int access ) = 0;

	void getFileListInDirectory( const AsciiString &currentDirectory, const AsciiString &originalDirectory, const AsciiString &searchName, FilenameList &filenameList, Bool searchSubdirectories ) const;
};

typedef std::map<AsciiString, ArchiveFile *> ArchiveFileMap;

class ArchiveFileSystem
{
public:
	ArchiveFileSystem();
	virtual ~ArchiveFileSystem();
	virtual void init( void ) = 0;
	virtual ArchiveFile *openArchiveFile( const Char *filename ) = 0;
	virtual void closeArchiveFile( const Char *filename ) = 0;
	virtual void closeAllArchiveFiles( void ) = 0;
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

	void getFileListInDirectory( const AsciiString &currentDirectory, const AsciiString &originalDirectory, const AsciiString &searchName, FilenameList &filenameList, Bool searchSubdirectories ) const;
	Bool getFileInfo( const AsciiString &filename, FileInfo *fileInfo ) const;
	AsciiString getArchiveFilenameForFile( const AsciiString &filename ) const;

protected:
	ArchiveFileMap m_archiveFileMap;	// +0x04
	ArchivedDirectoryInfo m_rootDirectory;	// +0x10
};

ArchiveFileSystem *TheArchiveFileSystem = NULL;

static inline void appendString( AsciiString &dest, const AsciiString &v ) { dest.StringBase<char>::concat( v.str(), v.getLength() ); }
static inline void appendChar( AsciiString &dest, char c ) { dest.StringBase<char>::concat( &c, 1 ); }
static inline const char *findChar( const AsciiString &str, char c )
{
	const char *cursor = str.str();
	const char *end = cursor + str.getLength();
	for( ; cursor != end; ++cursor )
		if( *cursor == c )
			return cursor;
	return NULL;
}


ArchiveFileSystem::ArchiveFileSystem()
{
}

Bool ArchiveFileSystem::doesFileExist(const Char *filename) const
{
	AsciiString remainingPath = filename;
	remainingPath.toLower();
	AsciiString pathComponent;

	const ArchivedDirectoryInfo *directoryInfo = &m_rootDirectory;

	remainingPath.nextToken(&pathComponent, "\\/");

	while (!findChar(pathComponent, '.') || findChar(remainingPath, '.'))
	{
		ArchivedDirectoryInfoMap::const_iterator directoryIt = directoryInfo->m_directories.find(pathComponent);
		if (directoryIt != directoryInfo->m_directories.end())
		{
			directoryInfo = &directoryIt->second;
			remainingPath.nextToken(&pathComponent, "\\/");
		}
		else
		{
			return false;
		}
	}

	if (directoryInfo->m_files.find(pathComponent) == directoryInfo->m_files.end()) {
		return false;
	}
	return true;
}

AsciiString ArchiveFileSystem::getArchiveFilenameForFile(const AsciiString& filename) const
{
	AsciiString remainingPath;
	remainingPath = filename;
	remainingPath.toLower();
	AsciiString pathComponent;
	AsciiString traversedPath;

	const ArchivedDirectoryInfo *directoryInfo = &m_rootDirectory;

	remainingPath.nextToken(&pathComponent, "\\/");

	while (!findChar(pathComponent, '.') || findChar(remainingPath, '.')) {

		ArchivedDirectoryInfoMap::const_iterator directoryIt = directoryInfo->m_directories.find(pathComponent);
		if (directoryIt != directoryInfo->m_directories.end())
		{
			directoryInfo = &directoryIt->second;
		}
		else
		{

			return AsciiString::TheEmptyString;
		}

		appendString(traversedPath, pathComponent);
		appendChar(traversedPath, '\\');

		remainingPath.nextToken(&pathComponent, "\\/");
	}

	ArchivedFileLocationMap::const_iterator fileLocationIt = directoryInfo->m_files.find(pathComponent);
	if (fileLocationIt != directoryInfo->m_files.end())
	{
		return fileLocationIt->second;
	}
	else
	{
		return AsciiString::TheEmptyString;
	}

}

ArchiveFileSystem::~ArchiveFileSystem() 
{
	ArchiveFileMap::iterator archiveIt = m_archiveFileMap.begin();
	while (archiveIt != m_archiveFileMap.end()) {
		ArchiveFile *archiveFile = archiveIt->second;
		if (archiveFile != NULL) {
			delete archiveFile;
			archiveFile = NULL;
		}
		archiveIt++;
	}
}

File * ArchiveFileSystem::openFile(const Char *filename, Int access )
{
	AsciiString archiveFilename;
	{
		AsciiString key(filename);
		archiveFilename = getArchiveFilenameForFile(key);
	}

	if (archiveFilename.getLength() == 0) {
		return NULL;
	}

	return m_archiveFileMap[archiveFilename]->openFile(filename, access);
}

File * ArchiveFileSystem::openFile(const Char *filename, Int access, Int offset, Int size)
{
	AsciiString archiveFilename;
	{
		AsciiString key(filename);
		archiveFilename = getArchiveFilenameForFile(key);
	}

	if (archiveFilename.getLength() == 0) {
		return NULL;
	}

	return m_archiveFileMap[archiveFilename]->openFile(filename, access, offset, size);
}

Bool ArchiveFileSystem::getFileInfo(const AsciiString& filename, FileInfo *fileInfo) const
{
	if (fileInfo == NULL) {
		return false;
	}

	if (filename.getLength() <= 0) {
		return false;
	}

	AsciiString archiveFilename = getArchiveFilenameForFile(filename);
	ArchiveFileMap::const_iterator archiveIt = m_archiveFileMap.find(archiveFilename);
	if (archiveIt != m_archiveFileMap.end())
	{
		return archiveIt->second->getFileInfo(filename, fileInfo);
	}
	else
	{
		return false;
	}
}

void ArchiveFileSystem::loadIntoDirectoryTree(const ArchiveFile *archiveFile, const AsciiString& archiveFilename, Bool overwrite)
{

	FilenameList filenameList;

	{
		AsciiString searchName("*");
		AsciiString originalDirectory("");
		AsciiString currentDirectory("");
		archiveFile->getFileListInDirectory(currentDirectory, originalDirectory, searchName, filenameList, true);
	}

	FilenameList::iterator it = filenameList.begin();

	while (it != filenameList.end()) {
		AsciiString path = *it;
		path.toLower();
		AsciiString token;
		AsciiString debugpath;

		ArchivedDirectoryInfo *dirInfo = &m_rootDirectory;

		Bool infoInPath;
		infoInPath = path.nextToken(&token, "\\/");

		while (infoInPath && (!findChar(token, '.') || findChar(path, '.'))) {
			ArchivedDirectoryInfoMap::iterator tempiter = dirInfo->m_directories.find(token);
			if (tempiter == dirInfo->m_directories.end()) 
			{
				dirInfo->m_directories[token].clear();
				dirInfo->m_directories[token].m_directoryName = token;
			}

			dirInfo = &(dirInfo->m_directories[token]);
			appendString(debugpath, token);
			appendChar(debugpath, '\\');
			infoInPath = path.nextToken(&token, "\\/");
		}

		if (dirInfo->m_files.find(token) == dirInfo->m_files.end() || overwrite) {
			AsciiString path2;
			path2 = debugpath;
			appendString(path2, token);
			dirInfo->m_files[token] = archiveFilename;
		}

		it++;
	}
}

void ArchiveFileSystem::getFileListInDirectory(const AsciiString& currentDirectory, const AsciiString& originalDirectory, const AsciiString& searchName, FilenameList &filenameList, Bool searchSubdirectories) const
{
	ArchiveFileMap::const_iterator archiveIt = m_archiveFileMap.begin();
	while (archiveIt != m_archiveFileMap.end()) {
		archiveIt->second->getFileListInDirectory(currentDirectory, originalDirectory, searchName, filenameList, searchSubdirectories);
		archiveIt++;
	}
}

