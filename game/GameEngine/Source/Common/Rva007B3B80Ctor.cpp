// cl: /O2 /Ob0

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GGen_dtor_007b3ba0@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?dup_007af1f0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?run@Rva007B3E60@@QAEXXZ" )() throw( ... );

class Rva007B12F0Base
{
public:
	Rva007B12F0Base();
	virtual void handle() = 0;

private:
	char m_pad[0x54];
public:
	BFME_TABLE_BASE
	virtual void rva007B12F0BaseSlot01() = 0;
	virtual void rva007B12F0BaseSlot02() = 0;
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0000af38@@YAXXZ
// (game/gen_small/thunks_004.cpp, matched gen-thunk, target 0x00baf200), so bind it there.
#pragma comment(linker, "/alternatename:??0Rva007B12F0Base@@QAE@XZ=?bfmeBase1050@BfmeB1050@@QAEXXZ")

class Rva007B3B80 : public Rva007B12F0Base
{
	int m_58;
	int m_5C;

public:
	Rva007B3B80();
public:
	BFME_TABLE_SLOT( handle, Rva007B12F0Base, "??_GGen_dtor_007b3ba0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( rva007B12F0BaseSlot01, Rva007B12F0Base, "?dup_007af1f0@@YAXXZ" )
	BFME_TABLE_SLOT( rva007B12F0BaseSlot02, Rva007B12F0Base, "?run@Rva007B3E60@@QAEXXZ" )
};

Rva007B3B80::Rva007B3B80()
{
	m_58 = 0;
	m_5C = 0;
}
