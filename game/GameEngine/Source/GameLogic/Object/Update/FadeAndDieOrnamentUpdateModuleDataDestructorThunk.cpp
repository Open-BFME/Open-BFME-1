// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Open-BFME5: FadeAndDieOrnamentUpdateModuleData dtor. SEH BFMERetailAsciiString member pin body 0x887940.

// Retail destroys this member with a direct call to
// StringBase<char>::releaseBuffer (0x00887940) -- the member is a retail
// AsciiString, not the WWLib Buffer whose own destructor is the 40-byte
// body at 0x009E1E30, so name it the way the other lifted ModuleData
// destructors already do.
class BFMERetailAsciiString
{
public:


public:
	void releaseBuffer();
};
// Destroys through a differently named helper so this TU emits no
// ??1BFMERetailAsciiString COMDAT: retail has exactly one selected copy of that
// thunk (the ledger's 0x0000D828 carve) and every emitter here collided with it
// (census duplicate, 28 units). The body is unchanged, so call sites still
// inline to ?releaseBuffer@BFMERetailAsciiString at 0x00887940.
class BfmeRetStringFadeAndDieOrnamentUpdateModuleDataDestructorThunk : public BFMERetailAsciiString
{
public:
	BfmeRetStringFadeAndDieOrnamentUpdateModuleDataDestructorThunk() { }
	~BfmeRetStringFadeAndDieOrnamentUpdateModuleDataDestructorThunk() { releaseBuffer(); }
};


#include "../../../../Include/Common/bfme_module_data_slots.h"

class FadeAndDieOrnamentUpdateModuleDataBase
{
public:
	virtual ~FadeAndDieOrnamentUpdateModuleDataBase() {}
private:
	unsigned char m_pad[0x4];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( FadeAndDieOrnamentUpdateModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( FadeAndDieOrnamentUpdateModuleDataBase )
};

class __declspec(novtable) FadeAndDieOrnamentUpdateModuleData : public FadeAndDieOrnamentUpdateModuleDataBase
{
public:
	virtual ~FadeAndDieOrnamentUpdateModuleData();
private:
	BfmeRetStringFadeAndDieOrnamentUpdateModuleDataDestructorThunk m_buffer;
};

// ??1FadeAndDieOrnamentUpdateModuleData@@UAE@XZ
FadeAndDieOrnamentUpdateModuleData::~FadeAndDieOrnamentUpdateModuleData()
{
}
