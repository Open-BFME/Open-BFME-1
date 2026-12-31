#pragma once

// EA's class Debug as the released game calls it: through a pointer, with virtual functions.
// Zero Hour's debug_debug.h has the same functions as static ones and declares the output
// operators in this order; retail's table (VA 0x01133058) holds them reversed, as the
// compiler lays out overloads. PreStaticInit's exported name returns the pointer's type.

class AsciiString;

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
