// cl: /O2

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GTileData@@UAEPAXI@Z" )() throw( ... );

// The exact constructor at 0x006D68A0 identifies this 30-byte scalar-deleting destructor.
// The default constructor is declared, not defined: its retail body (0x006D68A0,
// RefCountClass base) lives in TileData.cpp. The inline int overload only makes this
// TU emit the vtable and its scalar-deleting destructor.
class TileData
{
public:
	TileData();
	TileData(int) {}
	virtual ~TileData();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tileDataSlot01, TileData, "??_GTileData@@UAEPAXI@Z" )
};

void forceTileDataDeletingDestructor()
{
	TileData value(0);
}
