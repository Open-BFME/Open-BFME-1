// ??1Rva0090D090@@UAE@XZ
// experiment: reuse twin's exact base-class shape (9-slot vtable + virtual
// dtor) instead of the simpler BfmeThingUB placeholder, to test whether the
// richer base layout is what gives retail's push-ecx/push-esi 2-word frame.
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "wwstring.h"

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeGo1024E@BfmeE1024@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bytes@Rva0090C5C0TextureBytes@@QBEIXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0090C610@@QAEXI@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0044f300@@QAEIXZ")() throw(...);
extern "C" void __identifier("?method@Rva009EB8A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?ready@Rva009EB940Receiver@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva0044F310False@@QAE_NXZ")() throw(...);

class Rva009EB810TailBase
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual ~Rva009EB810TailBase();

private:
	char m_pad[0x10];
public:
	BFME_TABLE_BASE
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	virtual void tableSlot13() = 0;
	virtual void tableSlot14() = 0;
	virtual void tableSlot15() = 0;
	virtual void tableSlot16() = 0;
};

class Rva0090D090Owned
{
public:
	virtual void slot0();
	virtual void slot1(int);
};

class Rva0090D090 : public Rva009EB810TailBase
{
public:
	virtual ~Rva0090D090();

private:
	Rva0090D090Owned *m_owned;
	StringClass m_str;
public:
	BFME_TABLE_SLOT( tableSlot10, Rva009EB810TailBase, "?ready@Rva009EB940Receiver@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot11, Rva009EB810TailBase, "?method@Rva009EB8A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot12, Rva009EB810TailBase, "?bfmeGo1024E@BfmeE1024@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva009EB810TailBase, "?m@Gen_0044f300@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot14, Rva009EB810TailBase, "?bytes@Rva0090C5C0TextureBytes@@QBEIXZ" )
	BFME_TABLE_SLOT( tableSlot15, Rva009EB810TailBase, "?invoke@Rva0090C610@@QAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot16, Rva009EB810TailBase, "?value@Rva0044F310False@@QAE_NXZ" )
};

// ??1Rva0090D090@@UAE@XZ
Rva0090D090::~Rva0090D090()
{
	if (m_owned)
		m_owned->slot1(1);
}
