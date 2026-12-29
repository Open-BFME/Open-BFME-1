// cl: /DNDEBUG /MD /EHsc /O2 /Ob2

#include "../../../../Include/Common/bfme_table_slot.h"

#include "../../../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005EBC90Deleting, "?bfmeGoCUB@@YIXPAUBfmeThingCUB@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005EBC90Deleting@$0A@@@QAEPAXI@Z")() throw(...);

class T1A1_005DD290BodyView {};
extern "C" void __identifier( "?bfmeGoCUA@@YIXPAUBfmeThingCUA@@@Z" )() throw( ... );

class __declspec( novtable ) T1A1_005DD290
{
public:
	T1A1_005DD290( void *first, void *second );
	BFME_TABLE_BASE
	virtual void module0() = 0;
	virtual void module1() = 0;
	virtual void module2() = 0;
	virtual void module3() = 0;
	virtual void module4() = 0;
	virtual void module5() = 0;
	virtual void module6() = 0;
	// The matched body this destructor reaches, still filed under another name.
	virtual __forceinline ~T1A1_005DD290()
	{
		union { void ( *symbol )(); void ( T1A1_005DD290BodyView::*member )(); } call;
		call.symbol = &__identifier( "?bfmeGoCUA@@YIXPAUBfmeThingCUA@@@Z" );
		( ( ( T1A1_005DD290BodyView * )( void * )this )->*call.member )();
	}

private:
	unsigned int m_storage[ 4 ];
};

class ParticleModuleInterface005F2CA0
{
public:
	BFME_TABLE_BASE
	virtual void category0() = 0;
};

void s4Second();

class ParticleModule005F2CA0
	: public T1A1_005DD290,
	  public ParticleModuleInterface005F2CA0
{
public:
	BFME_TABLE_SLOT( module0, T1A1_005DD290, "?destroy@?$Rva005EBC90Deleting@$0A@@@QAEPAXI@Z" )
	virtual void module1() = 0;
	virtual void module2() = 0;
	virtual void module3() = 0;
	virtual void module4() = 0;
	virtual void module5() = 0;
	virtual void module6() = 0;
	ParticleModule005F2CA0( void *first, void *second );
};

ParticleModule005F2CA0::ParticleModule005F2CA0( void *first, void *second )
	: T1A1_005DD290( first, second )
{
	s4Second();
}
