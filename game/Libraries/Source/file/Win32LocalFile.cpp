// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/ini /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
// Win32LocalFile, retail block 0x009D1930..0x009D197E, vtable VA 0x01143C10. WorldBuilder names
// no file for this class; it is kept with the file library, where retail places it. Every slot but the
// destructor's is LocalFile's or File's, so the class overrides nothing else.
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
	virtual Int seek( Int bytes, seekMode mode ) = 0;				// slot 5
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

class LocalFile : public File
{
public:
	LocalFile();
	virtual ~LocalFile();

	virtual Bool open( const char *filename, Int access = 0 );
	virtual void close( void );
	virtual Int read( void *buffer, Int bytes );
	virtual Int write( const void *buffer, Int bytes );
	virtual Int seek( Int bytes, seekMode mode );
	virtual void nextLine( char *buf, Int bufSize );
	virtual Bool scanInt( Int &newInt );
	virtual Bool scanReal( Real &newReal );
	virtual Bool scanString( AsciiString &newString );
	virtual char *readEntireAndClose( void );
	virtual File *convertToRAMFile( void );

protected:
	HANDLE m_handle;		// +0x14
};

class Win32LocalFile : public LocalFile
{
public:
	Win32LocalFile();
	virtual ~Win32LocalFile();
};

// ??0Win32LocalFile@@QAE@XZ
Win32LocalFile::Win32LocalFile()
{
}

// ??1Win32LocalFile@@UAE@XZ
Win32LocalFile::~Win32LocalFile()
{
}
