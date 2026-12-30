// cl: /D_STLP_USE_STATIC_LIB
// stlport
#include <memory>

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00119EC0ReturnZero@@YAHXZ")() throw(...);
extern "C" void __identifier( "?getDisabledTypesToProcess@UpdateModule@@UBE?AV?$BitFlags@$0N@@@XZ" )() throw(...);


struct BfmeNodeZY
{
	BfmeNodeZY *m_bfmeNextZY;
	BfmeNodeZY *m_bfmePrevZY;
	void *m_bfmeValZY;
};

class BfmeListZY
{
public:
	BfmeListZY()
	{
		m_bfmeNodeZY = 0;

		BfmeNodeZY *n = (BfmeNodeZY *)_STL::__node_alloc<true, 0>::allocate(12);

		n->m_bfmeNextZY = n;
		n->m_bfmePrevZY = n;
		m_bfmeNodeZY = n;
	}

	~BfmeListZY();

	BfmeNodeZY *m_bfmeNodeZY;
};

class BfmeMultiBaseZY
{
public:
	virtual ~BfmeMultiBaseZY();

public:
	unsigned int m_bfme04ZY;
	unsigned int m_bfme08ZY;
};

class BfmeIfaceAZY
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( bfmeAnchorAZY, BfmeIfaceAZY, "?Rva00119EC0ReturnZero@@YAHXZ" )
};

// Retail table 0x0109E38C: a pure slot, then the UpdateModule body.
class BfmeIfaceBZY
{
public:
	BFME_TABLE_BASE
	virtual void bfmeAnchorBZY() = 0;
	BFME_TABLE_SLOT( bfmeDisabledTypesBZY, BfmeIfaceBZY, "?getDisabledTypesToProcess@UpdateModule@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

class Thing;
class ModuleData;

class ObjectHelper : public BfmeMultiBaseZY, public BfmeIfaceAZY, public BfmeIfaceBZY
{
public:
	ObjectHelper(Thing *thing, const ModuleData *moduleData);
protected:
	virtual ~ObjectHelper() {}
};

class BfmeOwnerZYBodyView {};
extern "C" void __identifier( "?setWakeFrame@UpdateModule@@IAEXPAVObject@@W4UpdateSleepTime@@@Z" )() throw( ... );
class BfmeOwnerZY : public ObjectHelper
{
public:
	BfmeOwnerZY(void *a, void *b);
	virtual ~BfmeOwnerZY() {}

	__declspec( noinline ) void bfmeInitZY(void *what, int limit)
	{
		union { void ( *symbol )(); void ( BfmeOwnerZYBodyView::*member )( void *, int ); } call;
		call.symbol = &__identifier( "?setWakeFrame@UpdateModule@@IAEXPAVObject@@W4UpdateSleepTime@@@Z" );
		( ( ( BfmeOwnerZYBodyView * )( void * )this )->*call.member )( what, limit );
	}

	unsigned int m_bfme14ZY;
	unsigned int m_bfme18ZY;
	unsigned int m_bfme1CZY;
	unsigned int m_bfme20ZY;
	BfmeListZY m_bfme24ZY;
};

BfmeOwnerZY::BfmeOwnerZY(void *a, void *b)
	: ObjectHelper((Thing *)a, (const ModuleData *)b)
{
	m_bfme20ZY = 0;
	bfmeInitZY((void *)m_bfme08ZY, 0x3fffffff);
}
