// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/ini /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
// readable body of ?Free_Definitions@DefinitionMgrClass@@: game/Libraries/Source/WWVegas/WWSaveLoad/definitionmgr.cpp
//
// The File base class. Its three subclasses' vtables all carry
// ?close@File@@UAEXXZ at slot 2, which is what identifies the family, and BFME's
// layout is Zero Hour's 15 File slots with two appended -- so slots 0..14 mean
// exactly what Zero Hour's file.h declares them to mean:
//
//   0x01143A38  MemoryReadFile
//   0x01143AA8  MemoryWriteFile
//   0x01143AF8  File itself
//
// The first two are named by their own constructors. 0x009CB3D0 installs
// 0x01143A38 and then sets the file's name to "<MemoryReadFile>"; 0x009CB4E0
// installs 0x01143AA8 and sets "<MemoryWriteFile>". That is the same kind of
// evidence "<no file>" gives for File -- a literal the object's own constructor
// uses to identify it -- and both classes are BFME-only, appearing nowhere in
// the Zero Hour tree.
//
// There are seven File vtables in all, found by looking for the ones that carry
// File::print (0x009CB6C0) at slot 10, which every subclass here inherits:
//
//   0x01143A38  MemoryReadFile        dtor 0x009CB440
//   0x01143AA8  MemoryWriteFile       dtor 0x009CB650
//   0x01143AF8  File                  dtor 0x009CB950
//   0x01143C10  Win32LocalFile        dtor 0x009D1960   ctor 0x009D1930
//   0x01143C58  RAMFile               dtor 0x009D1C30   ctor 0x009D1980
//   0x01143CA8  StreamingArchiveFile  dtor 0x009D22B0   ctor 0x009D20B0
//   0x01143D38  LocalFile             dtor 0x009D26C0   ctor 0x009D23E0
//
// So the family runs past 0x009CE000 into 0x009D2xxx. None of the last four set
// an identifying literal the way MemoryReadFile and MemoryWriteFile do, so they
// are named by construction instead:
//
// Win32LocalFileSystem's vtable is 0x01143B98 (its constructor is 0x009CDE10),
// and it is identified by two rows this ledger already carries -- slot 4 is
// ?doesFileExist@Win32LocalFileSystem@@UBE_NPBD@Z and slot 6 is
// ?getFileInfo@Win32LocalFileSystem@@UBE_NABVAsciiString@@PAUFileInfo@@@Z. Its
// slot 3, 0x009CDF50, is openFile: it does push 0x18 / call operator new /
// call 0x009D1930. So 0x009D1930 constructs what a local file system hands
// back, sizeof 0x18, and that constructor installs 0x01143C10 -- Win32LocalFile.
//
// 0x009D1930 chains to 0x009D23E0, which installs 0x01143D38 and stores -1 at
// +0x14. A base of Win32LocalFile holding an invalid-handle sentinel is
// LocalFile, and +0x14 is the OS file handle -- the one File's own +0x10 is not.
//
// The other two are named by the fields their constructors zero, matching Zero
// Hour's declarations exactly: 0x009D1980 calls File::File and zeroes +0x14,
// +0x18 and +0x1c, which is RAMFile's char *m_data / Int m_size / Int m_pos
// (sizeof 0x20); 0x009D20B0 calls that constructor and zeroes +0x20, +0x24 and
// +0x28, which is StreamingArchiveFile's File *m_file / Int m_startingPos /
// Int m_size on top of RAMFile (sizeof 0x2C). That also settles the "Streaming
// from a compressed archive file is not supported" lead: the string belongs to
// StreamingArchiveFile at 0x01143CA8, not to 0x01143C10.
//
// 0x01143AF8 is File's own: MemoryReadFile's constructor calls 0x009CB7A0 first,
// and that is what stores 0x01143AF8 and sets "<no file>", so 0x009CB7A0 is
// File::File and 0x009CB8C0 (which MemoryReadFile's deleting destructor calls)
// is File::~File. Counting slots forward from a vtable overruns into the next
// one -- .rdata packs them adjacently with nothing between -- so all three are
// 17 slots, not the 40 a naive walk reports for the last.
//
// Slots holding the same address in all three are File's own un-overridden
// implementations: slot 2 close (0x009CB880), slot 10 print (0x009CB6C0), and
// slots 15/16 (0x009CB760, 0x009CB790) -- the two BFME added, which Zero Hour
// has no name for.
//
// The class is declared here rather than taken from Zero Hour's Common/file.h
// because BFME's differs in the two ways close() shows: File is not a
// MemoryPoolObject here (m_deleteOnClose closes by deleting through the vtable,
// not through the pool's three-call sequence), and the member layout is proven
// directly -- m_nameStr at +4, m_open at +0xc, m_deleteOnClose at +0xd.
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

// ?open@File@@UAE_NPBDH@Z
// File's own slot 1 -- the base implementation subclasses call up into. It
// records the access mode and marks the file open; it never touches a handle,
// which is why every subclass vtable that does not override slot 1 points here.
Bool File::open( const char *filename, Int access )
{
	if( m_open )
	{
		return FALSE;
	}

	// This is exactly what `m_nameStr = filename` expands to, written out. It has
	// to be written out: going through operator= makes &m_nameStr a parameter of
	// an inlined member call, so it is materialised at the inline site -- above
	// the null/strlen diamond -- which occupies ecx, pushes filename into a
	// callee-saved register, and costs a third push/pop pair plus a loop-align
	// nop. Six bytes too many, and none of them where the difference is. Called
	// directly, the receiver sinks to the call and retail's shape falls out:
	// push len, push filename, lea ecx,[edi+4], call.
	((StringBase<char> *)&m_nameStr)->set( filename, filename ? (int)strlen( filename ) : 0 );

	if( (access & ( STREAMING | WRITE )) == ( STREAMING | WRITE ))
	{
		// illegal access
		return FALSE;
	}

	if( (access & ( TEXT | BINARY)) == ( TEXT | BINARY ))
	{
		// illegal access
		return FALSE;
	}

	if ( (access & (READ|WRITE)) == 0 )
	{
		access |= READ;
	}

	if ( !(access & (READ|APPEND)) )
	{
		access |= TRUNCATE;
	}

	if ( (access & (TEXT|BINARY)) == 0 )
	{
		access |= BINARY;
	}

	m_access = access;
	m_open = TRUE;
	return TRUE;
}

// ?size@File@@UAEHXZ
// Slot 11. Measures by seeking, so it works for any subclass that implements
// seek and nothing else -- which is why File, and the four subclasses that do
// not override it, all share this one body.
Int File::size( void )
{
	Int pos = seek( 0, CURRENT );
	Int size = seek( 0, END );

	seek( pos, START );

	return size < 0 ? 0 : size;
}

// ?position@File@@UAEHXZ
// Slot 12.
Int File::position( void )
{
	return seek( 0, CURRENT );
}

// Retail 0x009CB740, 30 bytes. Reads position through vtable slot 12 ([eax+0x30])
// and size through slot 11 ([edx+0x2c]), compares them, and returns the Bool via
// the sub/neg/sbb/inc idiom MSVC uses for `== 0`. position is called FIRST, which
// is the order this expression has to produce.
Bool File::eof( void )
{
	return position() == size();
}

// ?close@File@@UAEXXZ
// Must be called once per successful open(). Zero Hour ends with
// this->deleteInstance(); BFME clears m_deleteOnClose first and then deletes
// through vtable slot 0 -- a plain delete this, not MemoryPoolObject's
// getObjectMemoryPool/dtor/freeBlock sequence.
void File::close( void )
{
	if( m_open )
	{
		setName( "<no file>" );
		m_open = FALSE;
		if ( m_deleteOnClose )
		{
			m_deleteOnClose = FALSE;
			delete this;
		}
	}
}

// ?print@File@@UAA_NPBDZZ
// Slot 10, and the same address in all three vtables, so this is File's own.
// TEXT is 0x20 in m_access, read straight off retail's test byte ptr [esi+8], 0x20.
Bool File::print( const char *format, ... )
{
	char buffer[10*1024];
	Int len;

	if ( ! (m_access & TEXT ) )
	{
		return FALSE;
	}

	va_list args;
	va_start( args, format );
	len = vsprintf( buffer, format, args );
	va_end( args );

	if ( len >= sizeof(buffer) )
	{
		return FALSE;
	}

	return (write ( buffer, len ) == len);
}

// The derived classes have their own units: RAMFile.cpp, StreamingArchiveFile.cpp,
// LocalFile.cpp, Win32LocalFile.cpp and file_memoryfile.cpp, all in this directory.


// ??0File@@QAE@XZ
// Zeroes everything and gives the file the placeholder name. m_access starts at
// 0, i.e. NONE.
File::File()
:	m_access(0),
	m_open(FALSE),
	m_deleteOnClose(FALSE),
	m_mutex(NULL)
{
	setName( "<no file>" );
}

// ??1File@@UAE@XZ
// The word at +0x10 is a mutex handle, not a buffer: the call retail makes on
// it is KERNEL32!CloseHandle, read out of the import table at the IAT slot
// 0x01358CCC. That also explains why no esp adjustment follows it -- CloseHandle
// is __stdcall, so the callee cleans -- which is what the "some __stdcall
// deallocator" note here used to say without knowing which.
//
// This sat at 129 of 133 for a while, and the last four bytes were instruction
// order inside the inlined close(): retail pushes the "<no file>" pointer before
// computing &m_nameStr and we computed it first. The note here blamed the
// inlining rather than setName, on the grounds that the identical call in
// File::File matched. It was setName. Writing it as a direct set() instead of
// m_nameStr = name stops the receiver being materialised at the inline site, and
// that fixed this one without disturbing the five other call sites -- 42/42.
//
// Clears m_deleteOnClose before closing, so a File that would normally delete
// itself on close does not re-enter delete while already being destroyed.
File::~File()
{
	m_deleteOnClose = FALSE;
	close();

	if( m_mutex )
	{
		CloseHandle( m_mutex );
	}
}

// ?lock@File@@UAEXXZ
// Slot 15, one of the two BFME added. The mutex is created owned, so the first
// caller acquires it by creating it and every later caller waits.
void File::lock( void )
{
	if( m_mutex == NULL )
	{
		m_mutex = CreateMutex( NULL, TRUE, NULL );
	}
	else
	{
		WaitForSingleObject( m_mutex, INFINITE );
	}
}

// ?unlock@File@@UAEXXZ
// Slot 16. A File that was never locked has no mutex, hence the test.
void File::unlock( void )
{
	if( m_mutex != NULL )
	{
		ReleaseMutex( m_mutex );
	}
}
