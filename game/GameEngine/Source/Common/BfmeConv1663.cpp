// Open-BFME5 conversions.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00396AC0@@YAXXZ")() throw(...);

extern "C" void __identifier("??_GRva0042E2D0Deleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?translate@Rva005B5E50@@UAEHPBVRva005B5E50Message@@@Z")() throw(...);
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005B5560Deleting, "??1BfmeOwnVVD@@QAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005B5560Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSlot@Gen_005B53B0@@QAEPAXXZ")() throw(...);

class BfmeElemVVD
{
public:
	__forceinline ~BfmeElemVVD() { union { void (*raw)(); void (BfmeElemVVD::*call)(); } u; u.raw = __identifier("?Rva00396AC0@@YAXXZ"); (this->*u.call)(); }
	char m_bfmePad00[0x20];
};

class BfmeBaseVVD
{
public:
	BFME_TABLE_BASE
	virtual void translator0() = 0;
	BFME_TABLE_SLOT( translator1, BfmeBaseVVD, "??_GRva0042E2D0Deleting@@UAEPAXI@Z" )
	~BfmeBaseVVD() { }
};

class BfmeOwnVVD : public BfmeBaseVVD
{
public:
	BFME_TABLE_SLOT( translator2, BfmeBaseVVD, "?bfmeSlot@Gen_005B53B0@@QAEPAXXZ" )
	BFME_TABLE_SLOT( translator0, BfmeBaseVVD, "?translate@Rva005B5E50@@UAEHPBVRva005B5E50Message@@@Z" )
	BFME_TABLE_SLOT( translator1, BfmeBaseVVD, "?destroy@?$Rva005B5560Deleting@$0A@@@QAEPAXI@Z" )
	~BfmeOwnVVD();
	char m_bfmePad04[0x44];
	BfmeElemVVD m_bfme48[8];
};

BfmeOwnVVD *g_bfmeSingletonVVD = 0;

BfmeOwnVVD::~BfmeOwnVVD()
{
	if (g_bfmeSingletonVVD == this)
		g_bfmeSingletonVVD = 0;
}
