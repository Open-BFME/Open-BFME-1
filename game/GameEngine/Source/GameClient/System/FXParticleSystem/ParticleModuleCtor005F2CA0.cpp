// cl: /DNDEBUG /MD /EHsc /O2 /Ob2

#include "../../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GGen_dtor_005ebc90@@UAEPAXI@Z")() throw(...);

class T1A1_005DD290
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
	virtual ~T1A1_005DD290();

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
	BFME_TABLE_SLOT( module0, T1A1_005DD290, "??_GGen_dtor_005ebc90@@UAEPAXI@Z" )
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
