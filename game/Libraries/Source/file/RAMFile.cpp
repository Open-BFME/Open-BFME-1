// cl: /DNDEBUG /MD /EHsc
// RAMFile, retail block 0x009D1980..0x009D20A2, vtable VA 0x01143C58. EA's path for this
// unit is Libraries/Source/file/RAMFile.cpp (WorldBuilder). Evidence:
// targets/game/reverse/identity_evidence/file-library-ramfile-localfile.md
// BFME RAMFile methods recovered against the Zero Hour declaration order.
// File has BFME's lock/unlock additions before RAMFile's own overloads.

#include "../../../GameEngine/Include/Common/ScalarTypes.h"




#define FALSE false
#define TRUE true
#define NULL 0

#include "../WWVegas/WWLib/ascii_string.h"

// The scanners add one character at a time; retail has this pasted in.
template <> inline void StringBase<char>::concat( char value )
{
	char text[2];
	text[0] = value;
	concat( text, 1 );
}

class File
{
public:
    enum seekMode { START, CURRENT, END };

    File();
    Int getAccess(void) const { return m_access; }
    const Char *getName(void) const { return m_nameStr.str(); }
    virtual ~File();
    virtual Bool open(const Char *filename, Int access);
    virtual void close(void);
    virtual Int read(void *buffer, Int bytes) = 0;
    virtual Int write(const void *buffer, Int bytes) = 0;
    virtual Int seek(Int bytes, seekMode mode) = 0;
    virtual void nextLine(Char *buf, Int bufSize) = 0;
    virtual Bool scanInt(Int &newInt) = 0;
    virtual Bool scanReal(Real &newReal) = 0;
    virtual Bool scanString(AsciiString &newString) = 0;
    virtual Bool print(const Char *format, ...);
    virtual Int size(void);
    virtual Int position(void);
    virtual char *readEntireAndClose(void) = 0;
    virtual File *convertToRAMFile(void) = 0;
    virtual void lock(void);
    virtual void unlock(void);

protected:
    AsciiString m_nameStr;
    Int m_access;
    Bool m_open;
    Bool m_deleteOnClose;
    void *m_mutex;
};

class RAMFile : public File
{
public:
    RAMFile();
    virtual Bool open(const Char *filename, Int access);
    virtual void close(void);
    virtual Int read(void *buffer, Int bytes);
    virtual Int write(const void *buffer, Int bytes);
    virtual Int seek(Int bytes, seekMode mode);
    virtual void nextLine(Char *buf, Int bufSize);
    virtual Bool scanInt(Int &newInt);
    virtual Bool scanReal(Real &newReal);
    virtual Bool scanString(AsciiString &newString);
    virtual Bool open(File *file);
    virtual Bool openFromArchive(File *archiveFile, const AsciiString &filename,
                                 Int offset, Int size);
    virtual Bool copyDataToFile(File *localFile);
    virtual char *readEntireAndClose(void);
    virtual File *convertToRAMFile(void);

protected:
    virtual ~RAMFile();

protected:
    Char *m_data;
    Int m_pos;
    Int m_size;
};

extern "C" __declspec(dllimport) int __cdecl atoi(const char *text);
extern "C" __declspec(dllimport) double __cdecl atof(const char *text);
void *operator new[](unsigned int bytes);
void __cdecl operator delete[](void *block);

extern unsigned int bfmeReadYU(const unsigned char *data);
extern int bfmeRefPackDecode(const unsigned char *compressedData,
                             unsigned char *destination);

extern "C" void *__cdecl memcpy(void *dest, const void *src, unsigned int count);
#pragma intrinsic(memcpy)
extern "C" __declspec(dllimport) int __cdecl isspace(int c);

// ??0RAMFile@@QAE@XZ
// noinline: StreamingArchiveFile's constructor calls this body.
__declspec(noinline) RAMFile::RAMFile()
{
    m_data = NULL;
    m_pos = 0;
    m_size = 0;
}

// ??1RAMFile@@MAE@XZ
RAMFile::~RAMFile()
{
    delete [] m_data;
    File::close();
}

class FileSystem
{
public:
	File *openFile( const Char *filename, Int access );
};

extern FileSystem *TheFileSystem;

// ?open@RAMFile@@UAE_NPBDH@Z
Bool RAMFile::open( const Char *filename, Int access )
{
	File *file = TheFileSystem->openFile( filename, access );

	if ( file == NULL )
	{
		return FALSE;
	}

	Bool result = open( file );

	file->close();

	return result;
}

// ?close@RAMFile@@UAEXXZ
void RAMFile::close(void)
{
    if (m_data != NULL)
    {
        delete [] m_data;
        m_data = NULL;
    }

    File::close();
}

// ?read@RAMFile@@UAEHPAXH@Z
Int RAMFile::read(void *buffer, Int bytes)
{
    if (m_data == NULL)
    {
        return -1;
    }

    Int bytesLeft = m_size - m_pos;
    if (bytes > bytesLeft)
    {
        bytes = bytesLeft;
    }

    if (bytes > 0)
    {
        if (buffer != NULL)
        {
            memcpy(buffer, &m_data[m_pos], bytes);
        }
    }

    m_pos += bytes;
    return bytes;
}

// ?write@RAMFile@@UAEHPBXH@Z
Int RAMFile::write(const void * /*buffer*/, Int /*bytes*/)
{
    return -1;
}

// ?seek@RAMFile@@UAEHHW4seekMode@File@@@Z
Int RAMFile::seek(Int pos, seekMode mode)
{
    Int newPos;

    switch (mode)
    {
        case END:
            newPos = m_size + pos;
            break;
        case CURRENT:
            newPos = m_pos + pos;
            break;
        case START:
            newPos = pos;
            break;
        default:
            return -1;
    }

    if (newPos < 0)
    {
        newPos = 0;
    }
    else if (newPos > m_size)
    {
        newPos = m_size;
    }

    m_pos = newPos;
    return newPos;
}

// ?nextLine@RAMFile@@UAEXPADH@Z
void RAMFile::nextLine( char *buf, Int bufSize )
{
	Int i = 0;
	while( m_pos < m_size && m_data[m_pos] != '\n' )
	{
		if( buf != NULL && i < bufSize - 1 )
		{
			buf[i] = m_data[m_pos];
			++i;
		}
		++m_pos;
	}

	if( m_pos < m_size )
	{
		if( buf != NULL && i < bufSize )
		{
			buf[i] = m_data[m_pos];
			++i;
		}
		++m_pos;
	}

	if( buf != NULL )
	{
		if( i < bufSize )
		{
			buf[i] = 0;
		}
		else
		{
			buf[bufSize] = 0;
		}
	}

	if( m_pos >= m_size )
	{
		m_pos = m_size;
	}
}

// ?copyDataToFile@RAMFile@@UAE_NPAVFile@@@Z
Bool RAMFile::copyDataToFile(File *localFile)
{
    if (localFile == NULL)
    {
        return FALSE;
    }

    if (localFile->write(m_data, m_size) == m_size)
    {
        return TRUE;
    }

    return FALSE;
}

// ?convertToRAMFile@RAMFile@@UAEPAVFile@@XZ
File *RAMFile::convertToRAMFile(void)
{
    return this;
}

// ?readEntireAndClose@RAMFile@@UAEPADXZ
char *RAMFile::readEntireAndClose(void)
{
    if (m_data == NULL)
    {
        return new char[1];
    }

    char *tmp = m_data;
    m_data = NULL;  // the caller owns the block now

    close();

    return tmp;
}

// ?scanString@RAMFile@@UAE_NAAVAsciiString@@@Z
Bool RAMFile::scanString(AsciiString &newString)
{
    newString.clear();

    while ((m_pos < m_size) && isspace(m_data[m_pos]))
    {
        ++m_pos;
    }

    if (m_pos >= m_size)
    {
        m_pos = m_size;
        return FALSE;
    }

    do
    {
        Char value = m_data[m_pos];
        newString.StringBase<char>::concat(&value, 1);
        ++m_pos;
    }
    while ((m_pos < m_size) && !isspace(m_data[m_pos]));

    return TRUE;
}

// ?openFromArchive@RAMFile@@UAE_NPAVFile@@ABVAsciiString@@HH@Z
Bool RAMFile::openFromArchive(File *archiveFile, const AsciiString &filename,
                               Int offset, Int size)
{
    if (archiveFile == NULL)
    {
        return FALSE;
    }

    if (File::open(filename.str(), 0x41) == FALSE)
    {
        return FALSE;
    }

    if (m_data != NULL)
    {
        delete [] m_data;
        m_data = NULL;
    }

    if (size > 0)
    {
        Char *data = new Char[size];
        m_data = data;

        if (archiveFile->seek(offset, File::START) != offset)
        {
            return FALSE;
        }

        if (archiveFile->read(m_data, size) != size)
        {
            return FALSE;
        }

        m_size = size;

        if (size > 6)
        {
            Int decodedSize = (Int)bfmeReadYU((const unsigned char *)m_data);
            if (decodedSize > 0)
            {
                Char *decoded = new Char[decodedSize];
                bfmeRefPackDecode((const unsigned char *)m_data,
                                  (unsigned char *)decoded);
                delete [] m_data;
                m_data = decoded;
                m_size = decodedSize;
            }
        }

        m_nameStr = filename;
        return TRUE;
    }

    return FALSE;
}

// ?scanInt@RAMFile@@UAE_NAAH@Z
Bool RAMFile::scanInt(Int &newInt)
{
    newInt = 0;
    AsciiString tempstr;

    while ((m_pos < m_size) &&
           ((m_data[m_pos] < '0') || (m_data[m_pos] > '9')) &&
           (m_data[m_pos] != '-'))
    {
        ++m_pos;
    }

    if (m_pos >= m_size)
    {
        m_pos = m_size;
        return FALSE;
    }

    do
    {
        Char value[2];
        value[0] = m_data[m_pos];
        tempstr.StringBase<char>::concat(value, 1);
        ++m_pos;
    }
    while ((m_pos < m_size) &&
           ((m_data[m_pos] >= '0') && (m_data[m_pos] <= '9')));

    newInt = atoi(tempstr.str());
    return TRUE;
}

// ?scanReal@RAMFile@@UAE_NAAM@Z
Bool RAMFile::scanReal(Real &newReal)
{
    newReal = 0.0;
    AsciiString tempstr;
    Bool sawDec = FALSE;

    while ((m_pos < m_size) &&
           ((m_data[m_pos] < '0') || (m_data[m_pos] > '9')) &&
           (m_data[m_pos] != '-') && (m_data[m_pos] != '.'))
    {
        ++m_pos;
    }

    if (m_pos >= m_size)
    {
        m_pos = m_size;
        return FALSE;
    }

    do
    {
        Char value[2];
        value[0] = m_data[m_pos];
        tempstr.StringBase<char>::concat(value, 1);
        if (m_data[m_pos] == '.')
        {
            sawDec = TRUE;
        }
        ++m_pos;
    }
    while ((m_pos < m_size) &&
           (((m_data[m_pos] >= '0') && (m_data[m_pos] <= '9')) ||
            ((m_data[m_pos] == '.') && !sawDec)));

    newReal = (Real)atof(tempstr.str());
    return TRUE;
}

// ?open@RAMFile@@UAE_NPAVFile@@@Z
Bool RAMFile::open(File *file)
{
	if (file == NULL)
		return FALSE;

	Int access = file->getAccess();

	if (!File::open(file->getName(), access))
		return FALSE;

	m_size = file->size();
	m_data = new Char[m_size];

	if (m_data == NULL)
		return FALSE;

	m_size = file->read(m_data, m_size);

	if (m_size < 0)
	{
		delete [] m_data;
		m_data = NULL;
		return FALSE;
	}

	m_pos = 0;
	return TRUE;
}
