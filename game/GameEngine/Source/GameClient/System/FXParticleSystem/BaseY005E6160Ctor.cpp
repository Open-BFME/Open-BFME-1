// cl: /DNDEBUG /MD /EHsc /O2 /Ob2

#include "../../../../Include/Common/bfme_table_slot.h"
#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeSeed@Gen_005FE8E0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva005E61F0Named@@QBEPBDXZ")() throw(...);

extern "C" void __identifier("??_GGen_dtor_005e8040@@UAEPAXI@Z")() throw(...);

extern float GetGameClientRandomValueReal( float low, float high,
	char *file, int line );

class OwnerY005E6160;

extern "C" void __identifier("??_GGen_dtor_005e9c90@@UAEPAXI@Z")() throw(...);
class BaseY005E6160Primary
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( primarySlot, BaseY005E6160Primary, "??_GGen_dtor_005e8040@@UAEPAXI@Z" )
};

class BaseY005E6160Interface
{
public:
	virtual void interfaceSlot() = 0;
	virtual ~BaseY005E6160Interface();
};

class BaseY005E6160Value
{
public:
	BaseY005E6160Value() : m_sample( 0.0f ) {}
	BFME_TABLE_SLOT( valueSlot, BaseY005E6160Value, "??_GGen_dtor_005e9c90@@UAEPAXI@Z" )
	virtual ~BaseY005E6160Value();

protected:
	float m_sample;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot02, BaseY005E6160Value, "?name@Rva005E61F0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BaseY005E6160Value, "?bfmeSeed@Gen_005FE8E0@@QAEXPAVBfmeSeedTarget@@@Z" )
};

class BaseY005E6160
	: public BaseY005E6160Primary,
	  public BaseY005E6160Interface,
	  public BaseY005E6160Value
{
public:
	BaseY005E6160( OwnerY005E6160 *owner );
	virtual void baseSlot() = 0;
	BFME_TABLE_SLOT( valueSlot, BaseY005E6160Primary, "??_GGen_dtor_005e8040@@UAEPAXI@Z" )
};

BaseY005E6160::BaseY005E6160( OwnerY005E6160 * )
{
	char *source = "F:\\bfme\\Code\\gameengine\\Source\\GameClient\\System\\FXParticleSystem\\fxpswindmodule.cpp";
	m_sample = GetGameClientRandomValueReal( 0.7f, 1.3f, source, 402 );
}
