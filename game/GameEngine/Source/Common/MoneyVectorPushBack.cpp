// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /D_STLP_USE_STATIC_LIB
// stlport

#include "../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?loadPostProcess@Money@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva000CBAD0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@Money@@MAEXAAVXfer@@@Z")() throw(...);

class Xfer;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Snapshot
{
public:
	BFME_TABLE_BASE
	Snapshot();
	virtual ~Snapshot();
	virtual void snapshot1() = 0;
	virtual void snapshot2() = 0;
	virtual void snapshot3() = 0;

protected:
public:
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Money.h
class Money : public Snapshot
{
protected:
	BFME_TABLE_SLOT( snapshot1, Snapshot, "?loadPostProcess@Money@@MAEXXZ" )
	BFME_TABLE_SLOT( snapshot2, Snapshot, "?name@Rva000CBAD0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( snapshot3, Snapshot, "?DoXfer@Money@@MAEXAAVXfer@@@Z" )

private:
	unsigned char m_data[0x20];
};

#include <vector>

template class _STL::vector<Money>;
