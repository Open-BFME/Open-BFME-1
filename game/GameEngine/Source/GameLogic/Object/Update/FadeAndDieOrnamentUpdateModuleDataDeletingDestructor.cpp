// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
//
// Retail's FadeAndDieOrnamentUpdateModuleData vtable at 0x0108E838 names
// this scalar deleting destructor in slot zero. Its call target is the
// separately matched destructor body at 0x00126E70.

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
class BfmeRetStringFadeAndDieOrnamentUpdateModuleDataDeletingDestructor : public BFMERetailAsciiString
{
public:
	BfmeRetStringFadeAndDieOrnamentUpdateModuleDataDeletingDestructor() { }
	~BfmeRetStringFadeAndDieOrnamentUpdateModuleDataDeletingDestructor() { releaseBuffer(); }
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

class FadeAndDieOrnamentUpdateModuleData
	: public FadeAndDieOrnamentUpdateModuleDataBase
{
public:
	virtual ~FadeAndDieOrnamentUpdateModuleData();

private:
	BfmeRetStringFadeAndDieOrnamentUpdateModuleDataDeletingDestructor m_buffer;
};

// ~FadeAndDieOrnamentUpdateModuleData is matched out of line (FadeAndDieOrnamentUpdateModuleDataDestructorThunk.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceFadeAndDieOrnamentUpdateModuleDataDeletingDestructorCopy(const FadeAndDieOrnamentUpdateModuleData &that)
{
	FadeAndDieOrnamentUpdateModuleData value(that);
}
