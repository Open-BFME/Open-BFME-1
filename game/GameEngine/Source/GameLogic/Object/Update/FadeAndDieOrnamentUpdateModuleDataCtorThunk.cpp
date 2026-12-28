// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Open-BFME5: FadeAndDieOrnamentUpdate module-data constructor.
//
// The named friend_newModuleData factory at retail 0x00125BD0 allocates 0x38
// bytes and calls this body. Its matched destructor at 0x00126E70 independently
// fixes the retail AsciiString at +0x08.

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString() : m_data( 0 ) {}

	void clear() { releaseBuffer(); }

public:
	void releaseBuffer();
	char *m_data;
};
// Destroys through a differently named helper so this TU emits no
// ??1BFMERetailAsciiString COMDAT: retail has exactly one selected copy of that
// thunk (the ledger's 0x0000D828 carve) and every emitter here collided with it
// (census duplicate, 28 units). The body is unchanged, so call sites still
// inline to ?releaseBuffer@BFMERetailAsciiString at 0x00887940.
class BfmeRetStringFadeAndDieOrnamentUpdateModuleDataCtorThunk : public BFMERetailAsciiString
{
public:
	~BfmeRetStringFadeAndDieOrnamentUpdateModuleDataCtorThunk() { releaseBuffer(); }
};


struct FadeAndDieSettings
{
	FadeAndDieSettings()
		: m_zero18( 0 ), m_one1C( 1 ), m_one20( 1 ), m_one24( 1 ),
		  m_negative28( -1 ), m_negative2C( -1 ), m_zero30( 0 )
	{
	}

	unsigned int m_zero18;
	unsigned int m_one1C;
	unsigned int m_one20;
	unsigned int m_one24;
	int m_negative28;
	int m_negative2C;
	unsigned int m_zero30;
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class __declspec(novtable) FadeAndDieOrnamentUpdateModuleDataBase
{
public:
	virtual ~FadeAndDieOrnamentUpdateModuleDataBase();

private:
	unsigned int m_moduleData;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( FadeAndDieOrnamentUpdateModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( FadeAndDieOrnamentUpdateModuleDataBase )
};

class FadeAndDieOrnamentUpdateModuleData
	: public FadeAndDieOrnamentUpdateModuleDataBase
{
public:
	FadeAndDieOrnamentUpdateModuleData();
	virtual ~FadeAndDieOrnamentUpdateModuleData();

private:
	BfmeRetStringFadeAndDieOrnamentUpdateModuleDataCtorThunk m_name;
	float m_value0C;
	float m_value10;
	float m_value14;
	FadeAndDieSettings m_settings;
	unsigned char m_enabled;
	unsigned char m_pad35[ 3 ];
};

// ??0FadeAndDieOrnamentUpdateModuleData@@QAE@XZ
FadeAndDieOrnamentUpdateModuleData::FadeAndDieOrnamentUpdateModuleData()
	: m_value0C( 1.0f ),
	  m_value10( 1.0f ),
	  m_value14( 1.0f )
{
	m_settings.m_zero18 = 0;
	m_settings.m_zero30 = 0;
	m_name.clear();
	m_enabled = 1;
}
