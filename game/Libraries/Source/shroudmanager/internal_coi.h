#pragma once

// A "cell and object intersection": links one object's shroud data to one cell. The object
// owns an array of them; each cell keeps a list of the ones that point to it.
// EA's names: worldbuilder.exe asserts m_cell and m_owningObj, and names AddToCell,
// RemoveFromCell and GetObject. The other names are this file's own.

#include "shroudmanager_data.h"

// EA's class Debug as the released game calls it: through a pointer, with virtual functions.
// Zero Hour's debug_debug.h has the same functions as static ones and declares the output
// operators in this order; retail's table (VA 0x01133058) holds them reversed, as the
// compiler lays out overloads. PreStaticInit's exported name returns the pointer's type.

class Debug
{
public:
	class RepeatChar;
	class MemDump;
	class HResult;

	virtual Debug &operator<<( RepeatChar &c );
	virtual Debug &operator<<( const char *str );
	virtual Debug &operator<<( int val );
	virtual Debug &operator<<( unsigned val );
	virtual Debug &operator<<( long val );
	virtual Debug &operator<<( unsigned long val );
	virtual Debug &operator<<( bool val );
	virtual Debug &operator<<( float val );
	virtual Debug &operator<<( double val );
	virtual Debug &operator<<( short val );
	virtual Debug &operator<<( unsigned short val );
	virtual Debug &operator<<( __int64 val );
	virtual Debug &operator<<( unsigned __int64 val );
	virtual Debug &operator<<( const void *ptr );
	virtual Debug &operator<<( const MemDump &dump );
	virtual Debug &operator<<( const HResult &hres );

	virtual ~Debug();
	virtual bool AssertDone( int die );
	virtual bool CheckDone();
	virtual bool CrashDone( int die );
	virtual void slot50( const char *, int );
	virtual void WriteBuildInfo();
	virtual void InstallExceptionHandler();
	virtual bool SkipNext( unsigned int address, bool );
	virtual bool slot60();
	virtual Debug &CheckBegin( const char *file, int line, const char *expr );
	virtual Debug &LogBegin( const char *fileOrGroup );
	virtual Debug &CrashBegin( const char *file, int line );
};

// The names of these three are the ledger's.
extern void *g_Rva00F36E5C;
extern bool _bfme_debugReportingEnabled( void );
extern void _bfme_debugRecordCallsite( int kind );
#define TheDebug ( *(Debug **)&g_Rva00F36E5C )

// Zero Hour's DCRASH_RELEASE, which writes a message in the released game too.
#define DCRASH_RELEASE( msg ) \
	( _bfme_debugReportingEnabled() && ( _bfme_debugRecordCallsite( 1 ), TheDebug->slot60(), ( TheDebug->CrashBegin( 0, 0 ) << msg ).CrashDone( 2 ), true ) )

// Zero Hour's debug_macro.h: in the released game the checks leave only their condition.
#define DASSERT( expr )			( (void)0 )
#define DASSERT_MSG( expr, msg )	( (void)0 )
#define DFAIL_IF( cond )		if( cond )
#define DFAIL_IF_MSG( cond, msg )	if( cond )

class ShroudManagerCell;

class ShroudManagerCOI
{
public:
	void AddToCell( ShroudManagerCell *cell );
	void RemoveFromCell();

	ShroudManager::Data *GetObject() const { return m_owningObj; }
	ShroudManagerCOI *GetNext() const { return m_next; }

private:
	friend class ShroudManager::Data;

	ShroudManagerCell *m_cell;		// +0x00
	ShroudManager::Data *m_owningObj;	// +0x04
	ShroudManagerCOI **m_prevLink;		// +0x08
	ShroudManagerCOI *m_next;		// +0x0c
};

// What ShroudManager::Data allocates. Retail hands this constructor and destructor to the
// array helpers, and dir32_addresses.csv records the two addresses under this class name.
class Element : public ShroudManagerCOI
{
public:
	Element() {}
	~Element() {}
};
