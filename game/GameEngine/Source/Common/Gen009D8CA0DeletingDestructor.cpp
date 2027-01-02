// cl: /O2 /EHsc
//
// Gen009D8CA0 scalar-deleting destructor, retail 0x009D9090.
// Its matched three-argument constructor at 0x009D8CA0 installs the named
// vtable 0x01144180; slot zero of that table is this wrapper.  The complete
// destructor is the existing folded body at 0x009D8D00.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?value@Rva009D8CE0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?IsStoring@Xfer@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?IsCRC@Xfer@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?IsLightCRC@Xfer@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?beginBlock@Xfer@@UAEHPBD@Z" )() throw( ... );
extern "C" void __identifier( "?endBlock@Xfer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?skipBlock@Xfer@@UAEXPBD@Z" )() throw( ... );
extern "C" void __identifier( "?SkipBadBlock@XferLoad@@QAEXPAXH@Z" )() throw( ... );
extern "C" void __identifier( "?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAVVersion@0@@Z" )() throw( ... );
extern "C" void __identifier( "?identity@AlternateIdentityWithArgumentThunk@@QAEPAU1@H@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeAttach@Gen009D8BD0@@QAEPAV1@PAVBfmePeer@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAURGBAColorInt@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAURGBAColorReal@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAURGBColor@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAURealRange@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAUIRegion2D@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAURegion2D@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAUICoord2D@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAVCoord2D@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAUIRegion3D@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAURegion3D@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAUICoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAUCoord3DBase@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAVUnicodeString@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAM@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AA_J@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAI@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAH@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAG@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAF@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAE@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AAD@Z" )() throw( ... );
extern "C" void __identifier( "??8Xfer@@UAEAAV0@AA_N@Z" )() throw( ... );
extern "C" void __identifier( "?XferEnum@Xfer@@UAEAAV1@PBDPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?XferImpl@XferLoad@@UAEXIPAXI@Z" )() throw( ... );

class Gen009D8CA0Base
{
public:
	virtual ~Gen009D8CA0Base();
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
	virtual void tableSlot08() = 0;
	virtual void tableSlot09() = 0;
	virtual void tableSlot10() = 0;
	virtual void tableSlot11() = 0;
	virtual void tableSlot12() = 0;
	virtual void tableSlot13() = 0;
	virtual void tableSlot14() = 0;
	virtual void tableSlot15() = 0;
	virtual void tableSlot16() = 0;
	virtual void tableSlot17() = 0;
	virtual void tableSlot18() = 0;
	virtual void tableSlot19() = 0;
	virtual void tableSlot20() = 0;
	virtual void tableSlot21() = 0;
	virtual void tableSlot22() = 0;
	virtual void tableSlot23() = 0;
	virtual void tableSlot24() = 0;
	virtual void tableSlot25() = 0;
	virtual void tableSlot26() = 0;
	virtual void tableSlot27() = 0;
	virtual void tableSlot28() = 0;
	virtual void tableSlot29() = 0;
	virtual void tableSlot30() = 0;
	virtual void tableSlot31() = 0;
	virtual void tableSlot32() = 0;
	virtual void tableSlot33() = 0;
	virtual void tableSlot34() = 0;
	virtual void tableSlot35() = 0;
	virtual void tableSlot36() = 0;
	virtual void tableSlot37() = 0;
};

Gen009D8CA0Base::~Gen009D8CA0Base()
{
}

class Gen009D8CA0 : public Gen009D8CA0Base
{
public:
	virtual ~Gen009D8CA0();
public:
	BFME_TABLE_SLOT( tableSlot01, Gen009D8CA0Base, "?value@Rva009D8CE0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot02, Gen009D8CA0Base, "?IsStoring@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, Gen009D8CA0Base, "?IsCRC@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot04, Gen009D8CA0Base, "?IsLightCRC@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, Gen009D8CA0Base, "?beginBlock@Xfer@@UAEHPBD@Z" )
	BFME_TABLE_SLOT( tableSlot06, Gen009D8CA0Base, "?endBlock@Xfer@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot07, Gen009D8CA0Base, "?skipBlock@Xfer@@UAEXPBD@Z" )
	BFME_TABLE_SLOT( tableSlot08, Gen009D8CA0Base, "?SkipBadBlock@XferLoad@@QAEXPAXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Gen009D8CA0Base, "?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z" )
	BFME_TABLE_SLOT( tableSlot10, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAVVersion@0@@Z" )
	BFME_TABLE_SLOT( tableSlot11, Gen009D8CA0Base, "?identity@AlternateIdentityWithArgumentThunk@@QAEPAU1@H@Z" )
	BFME_TABLE_SLOT( tableSlot12, Gen009D8CA0Base, "?bfmeAttach@Gen009D8BD0@@QAEPAV1@PAVBfmePeer@@@Z" )
	BFME_TABLE_SLOT( tableSlot13, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAURGBAColorInt@@@Z" )
	BFME_TABLE_SLOT( tableSlot14, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAURGBAColorReal@@@Z" )
	BFME_TABLE_SLOT( tableSlot15, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAURGBColor@@@Z" )
	BFME_TABLE_SLOT( tableSlot16, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAURealRange@@@Z" )
	BFME_TABLE_SLOT( tableSlot17, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAUIRegion2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot18, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAURegion2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot19, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAUICoord2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot20, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAVCoord2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot21, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAUIRegion3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot22, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAURegion3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot23, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAUICoord3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot24, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAUCoord3DBase@@@Z" )
	BFME_TABLE_SLOT( tableSlot25, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( tableSlot26, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot27, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAM@Z" )
	BFME_TABLE_SLOT( tableSlot28, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AA_J@Z" )
	BFME_TABLE_SLOT( tableSlot29, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAI@Z" )
	BFME_TABLE_SLOT( tableSlot30, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAH@Z" )
	BFME_TABLE_SLOT( tableSlot31, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAG@Z" )
	BFME_TABLE_SLOT( tableSlot32, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAF@Z" )
	BFME_TABLE_SLOT( tableSlot33, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAE@Z" )
	BFME_TABLE_SLOT( tableSlot34, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AAD@Z" )
	BFME_TABLE_SLOT( tableSlot35, Gen009D8CA0Base, "??8Xfer@@UAEAAV0@AA_N@Z" )
	BFME_TABLE_SLOT( tableSlot36, Gen009D8CA0Base, "?XferEnum@Xfer@@UAEAAV1@PBDPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot37, Gen009D8CA0Base, "?XferImpl@XferLoad@@UAEXIPAXI@Z" )
};

Gen009D8CA0::~Gen009D8CA0()
{
}

void forceGen009D8CA0DeletingDestructor()
{
	Gen009D8CA0 value;
}
