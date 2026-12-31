// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/ini /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
// MemoryReadFile and MemoryWriteFile, retail block 0x009CB080..0x009CB66E, vtables VA
// 0x01143A38 and 0x01143AA8. EA's path for this unit is
// Libraries/Source/file/file_memoryfile.cpp (WorldBuilder).

#include "PreRTS.h"
#include "Common/AsciiString.h"

class File
{
public:
	// Access flags. TEXT is the bit print() tests -- retail is
	// test byte ptr [esi+8], 0x20 -- and READ|BINARY is what MemoryReadFile's
	// constructor stores (0x41).
	// The values beyond READ/WRITE/TEXT/BINARY are the ones File::open tests:
	// its two illegal-combination checks are `and 0x102` and `and 0x60`, and its
	// three defaulting steps are `test al,3 / or 1`, `test al,5 / or 0x10` and
	// `test al,0x60 / or 0x40` -- i.e. STREAMING|WRITE, TEXT|BINARY, READ|WRITE,
	// READ|APPEND and TEXT|BINARY against Zero Hour's numbering, unchanged.
	enum access
	{
		READ		= 0x0001,
		WRITE		= 0x0002,
		APPEND		= 0x0004,
		TRUNCATE	= 0x0010,
		TEXT		= 0x0020,
		BINARY		= 0x0040,
		STREAMING	= 0x0100
	};

	enum seekMode { START, CURRENT, END };

	File();
	// Non-virtual, so it adds no slot. Retail expresses it purely through the
	// two virtuals below, which is what pins their slot numbers independently.
	Bool eof( void );
	virtual ~File();							// slot 0
	virtual Bool open( const char *filename, Int access = 0 );	// slot 1
	virtual void close( void );					// slot 2
	virtual Int read( void *buffer, Int bytes ) = 0;			// slot 3
	virtual Int write( const void *buffer, Int bytes ) = 0;		// slot 4
	virtual Int seek( Int bytes, Int mode ) = 0;				// slot 5
	virtual void nextLine( char *buf, Int bufSize ) = 0;		// slot 6
	virtual Bool scanInt( Int &newInt ) = 0;				// slot 7
	virtual Bool scanReal( Real &newReal ) = 0;				// slot 8
	virtual Bool scanString( AsciiString &newString ) = 0;		// slot 9
	virtual Bool print( const char *format, ... );			// slot 10
	virtual Int size( void );					// slot 11
	virtual Int position( void );					// slot 12
	virtual char *readEntireAndClose( void ) = 0;			// slot 13
	virtual File *convertToRAMFile( void ) = 0;				// slot 14
	// Slots 15 and 16 are BFME additions Zero Hour has no name for. They are a
	// mutex acquire/release pair over m_mutex, read straight out of the imports
	// the two bodies call: 0x009CB760 reaches KERNEL32!CreateMutexA and
	// !WaitForSingleObject, 0x009CB790 reaches !ReleaseMutex.
	virtual void lock( void );					// slot 15
	virtual void unlock( void );					// slot 16

protected:
	// Spelled as a direct set() rather than m_nameStr = name. Going through
	// operator= makes &m_nameStr a parameter of an inlined member call, so it is
	// materialised at the inline site instead of at the call -- which shows up in
	// ~File as lea ecx,[esi+4] before the string push rather than after.
	void setName( const char *name )
	{
		((StringBase<char> *)&m_nameStr)->set( name, name ? (int)strlen( name ) : 0 );
	}

	AsciiString m_nameStr;		// +0x04
	Int m_access;				// +0x08
	Bool m_open;				// +0x0c
	Bool m_deleteOnClose;		// +0x0d
	// Not a file handle: lock() creates it with CreateMutexA and unlock()
	// releases it, so the CloseHandle in ~File is closing a mutex. The OS file
	// handle lives one field further on, in the subclass that owns it.
	HANDLE m_mutex;				// +0x10
};

class MemoryReadFile : public File
{
public:
	virtual Bool open( const char *filename, Int access = 0 );
	virtual Int read( void *buffer, Int bytes );
	virtual Int write( const void *buffer, Int bytes );
	virtual Int seek( Int bytes, Int mode );
	virtual void nextLine( char *buf, Int bufSize );
	virtual Bool scanInt( Int &newInt );
	virtual Bool scanReal( Real &newReal );
	virtual Bool scanString( AsciiString &newString );
	virtual Int size( void );
	virtual Int position( void );
	virtual char *readEntireAndClose( void );
	virtual File *convertToRAMFile( void );

public:
	MemoryReadFile( char *data, Int size );
	static File *Open( char *data, Int size );

private:
	char *m_data;			// +0x14
	Int m_size;				// +0x18
	Int m_pos;				// +0x1c
};

// ??0MemoryReadFile@@QAE@PADH@Z
// Wraps a block the caller already owns: nothing is copied, and the file reports
// itself as READ|BINARY and already open.
MemoryReadFile::MemoryReadFile( char *data, Int size )
{
	m_data = data;
	m_size = size;
	m_pos = 0;
	m_open = TRUE;
	m_access = READ | BINARY;
	setName( "<MemoryReadFile>" );
}

// ?Open@MemoryReadFile@@SAPAVFile@@PADH@Z
// EA's name: BFME 2's worldbuilder.exe has MemoryReadFile::Open in this function's assertion.
File *MemoryReadFile::Open( char *data, Int size )
{
	if( data == NULL && size != 0 )
	{
		return NULL;
	}

	return new MemoryReadFile( data, size );
}

// ?open@MemoryReadFile@@UAE_NPBDH@Z
Bool MemoryReadFile::open( const char * /*filename*/, Int /*access*/ )
{
	return FALSE;
}

// ?read@MemoryReadFile@@UAEHPAXH@Z
// The m_pos update is deliberately OUTSIDE the if(bytes), which is what the
// earlier attempts here got wrong while chasing the edi restore. Retail's
// zero-length branch is `je 0x009CB0D4`, and 0x009CB0D4 IS the
// `add [edx+0x1c], eax` -- so a zero-byte read still runs the (zero) update
// rather than skipping it. Once the update is hoisted out, the register
// restores fall into retail's order on their own: pop esi/edi at the join of
// the buffer test, then the add, then pop ebx.
Int MemoryReadFile::read( void *buffer, Int bytes )
{
	if( bytes < 0 )
	{
		return -1;
	}

	// Unsigned compare: retail is jbe, not jle. The negative case is already
	// gone by here, so the clamp is done in UnsignedInt.
	UnsignedInt remaining = (UnsignedInt)m_size - (UnsignedInt)m_pos;
	if( (UnsignedInt)bytes > remaining )
	{
		bytes = remaining;
	}

	if( bytes )
	{
		if( buffer )
		{
			memcpy( buffer, m_data + m_pos, bytes );
		}
	}
	m_pos += bytes;

	return bytes;
}

// ?write@MemoryReadFile@@UAEHPBXH@Z
// Read-only, so writing always fails.
Int MemoryReadFile::write( const void * /*buffer*/, Int /*bytes*/ )
{
	return -1;
}

// ?seek@MemoryReadFile@@UAEHHH@Z
Int MemoryReadFile::seek( Int bytes, Int mode )
{
	Int pos;

	switch( mode )
	{
		case 0:		// START
			pos = bytes;
			break;
		case 1:		// CURRENT
			pos = m_pos + bytes;
			break;
		case 2:		// END
			pos = m_size + bytes;
			break;
		default:
			return -1;
	}

	if( (UnsignedInt)pos > (UnsignedInt)m_size )
	{
		return -1;
	}

	m_pos = pos;
	return pos;
}

// ?nextLine@MemoryReadFile@@UAEXPADH@Z
void MemoryReadFile::nextLine( char * /*buf*/, Int /*bufSize*/ )
{
}

// ?scanInt@MemoryReadFile@@UAE_NAAH@Z
Bool MemoryReadFile::scanInt( Int & /*newInt*/ )
{
	return FALSE;
}

// ?scanReal@MemoryReadFile@@UAE_NAAM@Z
Bool MemoryReadFile::scanReal( Real & /*newReal*/ )
{
	return FALSE;
}

// ?scanString@MemoryReadFile@@UAE_NAAVAsciiString@@@Z
Bool MemoryReadFile::scanString( AsciiString & /*newString*/ )
{
	return FALSE;
}

// ?size@MemoryReadFile@@UAEHXZ
Int MemoryReadFile::size( void )
{
	return m_size;
}

// ?position@MemoryReadFile@@UAEHXZ
Int MemoryReadFile::position( void )
{
	return m_pos;
}

// ?readEntireAndClose@MemoryReadFile@@UAEPADXZ
// Hands back a copy of the whole block and closes. An empty file still returns
// an allocation rather than NULL, so the caller can always delete[] the result.
char *MemoryReadFile::readEntireAndClose( void )
{
	if( m_size == 0 )
	{
		close();
		return NEW char[1];
	}

	char *buffer = NEW char[m_size];
	memcpy( buffer, m_data, m_size );
	close();
	return buffer;
}

// ?convertToRAMFile@MemoryReadFile@@UAEPAVFile@@XZ
// Already in memory, so it is its own RAM file.
File *MemoryReadFile::convertToRAMFile( void )
{
	return this;
}

//-----------------------------------------------------------------------------
// MemoryWriteFile -- a File that accumulates into a heap buffer it grows itself.
// Named by its constructor at 0x009CB4E0, which installs vtable 0x01143AA8 and
// sets the file's name to "<MemoryWriteFile>". BFME-only, like MemoryReadFile.
//
// Same three members as MemoryReadFile, plus m_capacity at +0x20: the
// buffer is realloc'd to 2*needed + 0x1000 whenever a write would run past it,
// so it grows geometrically with a 4K floor.
//-----------------------------------------------------------------------------
class MemoryWriteFile : public File
{
public:
	virtual Bool open( const char *filename, Int access = 0 );
	virtual Int read( void *buffer, Int bytes );
	virtual Int write( const void *buffer, Int bytes );
	virtual Int seek( Int bytes, Int mode );
	virtual void nextLine( char *buf, Int bufSize );
	virtual Bool scanInt( Int &newInt );
	virtual Bool scanReal( Real &newReal );
	virtual Bool scanString( AsciiString &newString );
	virtual Int size( void );
	virtual Int position( void );
	virtual char *readEntireAndClose( void );
	virtual File *convertToRAMFile( void );

public:
	MemoryWriteFile( const char *name );
	char *Rva009CB1F0TakeData( Int *size );
	virtual ~MemoryWriteFile();

private:
	char *m_data;			// +0x14
	Int m_numBytes;				// +0x18
	Int m_curPos;				// +0x1c
	Int m_capacity;			// +0x20
	AsciiString m_pendingName;	// +0x24 -- the destructor releases it
};

// 71 of 173 bytes. Content matches -- same stores, same fallback, same 0x42 --
// but retail keeps its zero in edx, a caller-saved register it can use freely
// because nothing between the File::File call and the name test is a call. We
// put the zero in ebx, which costs a third callee-saved push, because the
// implicit m_pendingName construction lands before the body assignments in our
// schedule and after them in retail's. Same class of difference as
// friend_parseRankDefinition.
// Starts with no buffer at all; the first write allocates. Reports itself as
// WRITE|BINARY and already open. A null name falls back to the placeholder, the
// same way File's own constructor uses "<no file>".
// The first four go in the initialiser list, not the body. Members are
// initialised in declaration order and before the body runs, so retail zeroing
// m_data..m_capacity BEFORE constructing m_pendingName is only possible if they
// are initialisers -- body assignments would land after every member's
// construction, which is four stores in the wrong place.
// Retail 0x009CB590, 94 bytes. The body is one delete; everything else the 94
// bytes contain is compiler-generated and confirms the layout: the vptr store of
// 0x01143AA8 (MemoryWriteFile's vtable -- its slot 0 is ??_GMemoryWriteFile at
// 0x009CB650), then m_pendingName's releaseBuffer at this+0x24, then ~File.
MemoryWriteFile::~MemoryWriteFile()
{
	delete [] m_data;
}

MemoryWriteFile::MemoryWriteFile( const char *name )
: m_data(NULL), m_numBytes(0), m_curPos(0), m_capacity(0)
{
	m_open = TRUE;
	m_access = WRITE | BINARY;

	if( name )
	{
		setName( name );
	}
	else
	{
		setName( "<MemoryWriteFile>" );
	}
}

// ?open@MemoryWriteFile@@UAE_NPBDH@Z
Bool MemoryWriteFile::open( const char * /*filename*/, Int /*access*/ )
{
	return FALSE;
}

// ?read@MemoryWriteFile@@UAEHPAXH@Z
// Write-only, so reading always fails.
Int MemoryWriteFile::read( void * /*buffer*/, Int /*bytes*/ )
{
	return -1;
}

// ?write@MemoryWriteFile@@UAEHPBXH@Z
Int MemoryWriteFile::write( const void *buffer, Int bytes )
{
	if( bytes < 0 )
	{
		return -1;
	}

	if( bytes > 0 && buffer == NULL )
	{
		return -1;
	}

	Int needed = m_curPos + bytes;
	if( (UnsignedInt)needed > (UnsignedInt)m_capacity )
	{
		m_capacity = needed * 2 + 0x1000;
		m_data = (char *)realloc( m_data, m_capacity );
	}

	memcpy( m_data + m_curPos, buffer, bytes );

	m_curPos += bytes;
	if( (UnsignedInt)m_curPos > (UnsignedInt)m_numBytes )
	{
		m_numBytes = m_curPos;
	}

	return bytes;
}

// ?seek@MemoryWriteFile@@UAEHHH@Z
Int MemoryWriteFile::seek( Int bytes, Int mode )
{
	Int pos;

	switch( mode )
	{
		case 0:		// START
			pos = bytes;
			break;
		case 1:		// CURRENT
			pos = m_curPos + bytes;
			break;
		case 2:		// END
			pos = m_numBytes + bytes;
			break;
		default:
			return -1;
	}

	if( (UnsignedInt)pos > (UnsignedInt)m_numBytes )
	{
		return -1;
	}

	m_curPos = pos;
	return pos;
}

// ?nextLine@MemoryWriteFile@@UAEXPADH@Z
void MemoryWriteFile::nextLine( char * /*buf*/, Int /*bufSize*/ )
{
}

// ?scanInt@MemoryWriteFile@@UAE_NAAH@Z
Bool MemoryWriteFile::scanInt( Int & /*newInt*/ )
{
	return FALSE;
}

// ?scanReal@MemoryWriteFile@@UAE_NAAM@Z
Bool MemoryWriteFile::scanReal( Real & /*newReal*/ )
{
	return FALSE;
}

// ?scanString@MemoryWriteFile@@UAE_NAAVAsciiString@@@Z
Bool MemoryWriteFile::scanString( AsciiString & /*newString*/ )
{
	return FALSE;
}

// ?size@MemoryWriteFile@@UAEHXZ
Int MemoryWriteFile::size( void )
{
	return m_numBytes;
}

// ?position@MemoryWriteFile@@UAEHXZ
Int MemoryWriteFile::position( void )
{
	return m_curPos;
}

// ?readEntireAndClose@MemoryWriteFile@@UAEPADXZ
// Nothing to hand back: this file exists to be written into.
char *MemoryWriteFile::readEntireAndClose( void )
{
	return NULL;
}

// ?convertToRAMFile@MemoryWriteFile@@UAEPAVFile@@XZ
File *MemoryWriteFile::convertToRAMFile( void )
{
	return this;
}

// Retail 0x009CB1F0: gives the buffer and its size to the caller and closes the file.
char *MemoryWriteFile::Rva009CB1F0TakeData( Int *size )
{
	*size = m_numBytes;
	char *data = m_data;
	m_capacity = 0;
	m_curPos = 0;
	m_numBytes = 0;
	m_data = NULL;
	close();
	return data;
}

// Retail 0x009CB5F0, the write counterpart of MemoryReadFile::Open.
File *Rva009CB5F0CreateMemoryWriteFile( const char *name )
{
	return new MemoryWriteFile( name );
}
