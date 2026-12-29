// Open-BFME5 conversions.

#include "../../Include/Common/bfme_table_slot.h"

#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva00361B00Deleting, "??1BfmeOwnVUM@@QAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva00361B00Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GLivingWorldPlayerArmy@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva00360A10Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00362bd0@@QAEIXZ")() throw(...);
extern "C" void __identifier("?xfer@LivingWorldPlayerArmy@@UAEXPAVXfer@@@Z")() throw(...);

extern "C" void __identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ")() throw(...);
class BfmeStrNVUM
{
public:
	~BfmeStrNVUM() { bfmeClearNVUM(); }
	char *m_bfme00;

private:
	__forceinline void bfmeClearNVUM()
	{
		union { void (*symbol)(); void (BfmeStrNVUM::*member)(); } call;
		call.symbol = &__identifier("?releaseBuffer@?$StringBase@D@@AAEXXZ");
		(this->*call.member)();
	}
};

extern "C" void __identifier("?releaseBuffer@?$StringBase@G@@AAEXXZ")() throw(...);
class BfmeStrWVUM
{
public:
	~BfmeStrWVUM() { bfmeClearWVUM(); }
	unsigned short *m_bfme00;

private:
	__forceinline void bfmeClearWVUM()
	{
		union { void (*symbol)(); void (BfmeStrWVUM::*member)(); } call;
		call.symbol = &__identifier("?releaseBuffer@?$StringBase@G@@AAEXXZ");
		(this->*call.member)();
	}
};

class BfmeOwnVUM
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( army0, BfmeOwnVUM, "?destroy@?$Rva00361B00Deleting@$0A@@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( army1, BfmeOwnVUM, "??_GLivingWorldPlayerArmy@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( army2, BfmeOwnVUM, "?Rva00360A10Noop@@YAXXZ" )
	BFME_TABLE_SLOT( army3, BfmeOwnVUM, "?m@Gen_00362bd0@@QAEIXZ" )
	BFME_TABLE_SLOT( army4, BfmeOwnVUM, "?xfer@LivingWorldPlayerArmy@@UAEXPAVXfer@@@Z" )
	~BfmeOwnVUM();
	BfmeStrNVUM m_bfme04;
	char m_bfmePad08[0x44];
	BfmeStrNVUM m_bfme4c;
	char m_bfmePad50[0x28];
	BfmeStrWVUM m_bfme78;
	char m_bfmePad7c[0x30];
	BfmeStrNVUM m_bfmeac;
	BfmeStrNVUM m_bfmeb0;
};

BfmeOwnVUM::~BfmeOwnVUM()
{
}
