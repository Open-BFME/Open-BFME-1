// ??0Rva000C8480Owner@@QAE@XZ
#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GGen_dtor_000c8590@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva000C84D0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva000C84E0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@Rva000C84F0MissionStats@@QAEXPAVXfer@@@Z")() throw(...);

struct Rva000C8480Owner {
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot00, Rva000C8480Owner, "??_GGen_dtor_000c8590@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot01, Rva000C8480Owner, "?Rva000C84D0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Rva000C8480Owner, "?name@Rva000C84E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva000C8480Owner, "?xfer@Rva000C84F0MissionStats@@QAEXPAVXfer@@@Z" )
	int m_a[0x20];
	int m_aCount;
	int m_b[0x20];
	int m_bCount;
	Rva000C8480Owner();
};
Rva000C8480Owner::Rva000C8480Owner()
{
	for (int i = 0; i < 0x20; ++i) {
		m_a[i] = 0;
		m_b[i] = 0;
	}
	m_aCount = 0;
	m_bCount = 0;
}
