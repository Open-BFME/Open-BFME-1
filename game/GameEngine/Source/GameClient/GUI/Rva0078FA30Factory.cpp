// cl: /O2 /Ob1 /GF /Gy /MD /EHsc /GR /DNDEBUG /DWIN32 /D_WINDOWS

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?invoke@Rva00793E20ExplicitThisForwarder@@QAEXPAX00@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00793DB0ExplicitThisForwarder@@QAEXPAX00@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeSubmit@Gen_00795fd0@@QAEHPAX@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeDispatch@Gen_004655b0@@QAEHPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?run@Rva00793DE0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?is@Rva00477D80@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0078faa0@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0078FA20@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?has@Rva004653C0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0078D120@@QBEEXZ" )() throw( ... );

class Rva0078FA30Base
{
public:
	Rva0078FA30Base( int value );
	virtual ~Rva0078FA30Base();

private:
	char m_unreconstructed[ 0x2F4 ];
public:
	BFME_TABLE_BASE
	virtual void rva0078FA30BaseSlot01() = 0;
	virtual void rva0078FA30BaseSlot02() = 0;
	virtual void rva0078FA30BaseSlot03() = 0;
	virtual void rva0078FA30BaseSlot04() = 0;
	virtual void rva0078FA30BaseSlot05() = 0;
	virtual void rva0078FA30BaseSlot06() = 0;
	virtual void rva0078FA30BaseSlot07() = 0;
	virtual void rva0078FA30BaseSlot08() = 0;
	virtual void rva0078FA30BaseSlot09() = 0;
	virtual void rva0078FA30BaseSlot10() = 0;
};

class Rva0078FA30Product : public Rva0078FA30Base
{
public:
	Rva0078FA30Product( int value ) : Rva0078FA30Base( value ) {}
	virtual ~Rva0078FA30Product();
public:
	BFME_TABLE_SLOT( rva0078FA30BaseSlot01, Rva0078FA30Base, "?invoke@Rva00793E20ExplicitThisForwarder@@QAEXPAX00@Z" )
	BFME_TABLE_SLOT( rva0078FA30BaseSlot02, Rva0078FA30Base, "?invoke@Rva00793DB0ExplicitThisForwarder@@QAEXPAX00@Z" )
	BFME_TABLE_SLOT( rva0078FA30BaseSlot03, Rva0078FA30Base, "?bfmeSubmit@Gen_00795fd0@@QAEHPAX@Z" )
	BFME_TABLE_SLOT( rva0078FA30BaseSlot04, Rva0078FA30Base, "?bfmeDispatch@Gen_004655b0@@QAEHPAX0@Z" )
	BFME_TABLE_SLOT( rva0078FA30BaseSlot05, Rva0078FA30Base, "?run@Rva00793DE0@@QAEHXZ" )
	BFME_TABLE_SLOT( rva0078FA30BaseSlot06, Rva0078FA30Base, "?is@Rva00477D80@@QBE_NXZ" )
	BFME_TABLE_SLOT( rva0078FA30BaseSlot07, Rva0078FA30Base, "?m@Gen_0078faa0@@QAEIXZ" )
	BFME_TABLE_SLOT( rva0078FA30BaseSlot08, Rva0078FA30Base, "?get@Rva0078FA20@@QBEEXZ" )
	BFME_TABLE_SLOT( rva0078FA30BaseSlot09, Rva0078FA30Base, "?has@Rva004653C0@@QAE_NXZ" )
	BFME_TABLE_SLOT( rva0078FA30BaseSlot10, Rva0078FA30Base, "?get@Rva0078D120@@QBEEXZ" )
};

Rva0078FA30Product *__stdcall rva0078FA30Create( int value )
{
	return new Rva0078FA30Product( value );
}
