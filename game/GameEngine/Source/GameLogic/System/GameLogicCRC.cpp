// cl: /DNDEBUG /MD /EHsc
// BFME GameLogic CRC at RVA 0x00383150 (499 bytes).
// The retail ABI takes ONE optional byte-stream pointer and returns with ret 4.
// The report caller at 0x00065470 passes literal zero, not a mode plus string.
// The nonzero argument path forwards its pointer to the stream writer that
// emits EALA/RTS2 through stream vslot +0x10 (0x009D6300 -> 0x009D8460).
// Local views below preserve the observed BFME layouts without changing ZH headers.
// CRC transfer class spelling is reconstructed: constructor 0x0006B190 calls
// base 0x009D8630, installs vtable 0x01075B08, and owns flag +0x40/CRC +0x44.
// Base spelling follows the existing recovered block writer at 0x009D88F0.
#include "../../../Include/Common/bfme_table_slot.h"
class Snapshot { public: virtual ~Snapshot(); };
class BfmeByteStream;
extern "C" void __identifier("?bfmeClose@Gen009D6DD0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeActivate@Gen009D6300@@QAE_NPAX@Z")() throw(...);
extern "C" void __identifier("?IsLoading@Xfer@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?get@Rva0006B390True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?IsCRC@Xfer@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?IsLightCRC@Xfer@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?endBlock@XferSave@@UAEXXZ")() throw(...);
extern "C" void __identifier("?method@Rva009D6E00@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?SkipBadBlock@Xfer@@UAEXAAVSnapshot@@I@Z")() throw(...);
extern "C" void __identifier("?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAVVersion@0@@Z")() throw(...);
extern "C" void __identifier("?rva009D7DE0@XferSave@@UAEAAV1@AAUXferReservedTag@@@Z")() throw(...);
extern "C" void __identifier("?bfmeAttach@Gen009D6E10@@QAEPAV1@PAVBfmePeer@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURGBAColorInt@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURGBAColorReal@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURGBColor@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURealRange@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUIRegion2D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURegion2D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUICoord2D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAVCoord2D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUIRegion3D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURegion3D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUICoord3D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUCoord3DBase@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAVUnicodeString@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAM@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AA_J@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAI@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAH@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAG@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAF@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAE@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAD@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AA_N@Z")() throw(...);
extern "C" void __identifier("?XferEnum@Xfer@@UAEAAV1@PBDPAXI@Z")() throw(...);
extern "C" void __identifier("?XferEnum@XferSave@@UAEXPAXPBXI@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0006b3a0@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?getShouldFade@AudioEventRTS@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?beginBlock@Rva009D8630BlockWriter@@UAEHPBD@Z")() throw(...);
extern "C" void __identifier("?XferImpl@XferMD5CRC@@QAEXPAXPBXI@Z")() throw(...);
class Gen_009D83D0 {
public:
	Gen_009D83D0();
	virtual ~Gen_009D83D0();
	__forceinline bool open(BfmeByteStream*a1)
	{
		union { void (*symbol)(); bool (Gen_009D83D0::*member)(BfmeByteStream*); } call;
		call.symbol = &__identifier("?bfmeActivate@Gen009D6300@@QAE_NPAX@Z");
		return (this->*call.member)(a1);
	}
	__forceinline void close()
	{
		union { void (*symbol)(); void (Gen_009D83D0::*member)(); } call;
		call.symbol = &__identifier("?bfmeClose@Gen009D6DD0@@QAEXXZ");
		(this->*call.member)();
	}
private: char data[0x3c];
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Gen_009D83D0, "?IsLoading@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot02, Gen_009D83D0, "?get@Rva0006B390True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, Gen_009D83D0, "?IsCRC@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot04, Gen_009D83D0, "?IsLightCRC@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, Gen_009D83D0, "?beginBlock@Rva009D8630BlockWriter@@UAEHPBD@Z" )
	BFME_TABLE_SLOT( tableSlot06, Gen_009D83D0, "?endBlock@XferSave@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot07, Gen_009D83D0, "?method@Rva009D6E00@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot08, Gen_009D83D0, "?SkipBadBlock@Xfer@@UAEXAAVSnapshot@@I@Z" )
	BFME_TABLE_SLOT( tableSlot09, Gen_009D83D0, "?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z" )
	BFME_TABLE_SLOT( tableSlot10, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAVVersion@0@@Z" )
	BFME_TABLE_SLOT( tableSlot11, Gen_009D83D0, "?rva009D7DE0@XferSave@@UAEAAV1@AAUXferReservedTag@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Gen_009D83D0, "?bfmeAttach@Gen009D6E10@@QAEPAV1@PAVBfmePeer@@@Z" )
	BFME_TABLE_SLOT( tableSlot13, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAURGBAColorInt@@@Z" )
	BFME_TABLE_SLOT( tableSlot14, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAURGBAColorReal@@@Z" )
	BFME_TABLE_SLOT( tableSlot15, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAURGBColor@@@Z" )
	BFME_TABLE_SLOT( tableSlot16, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAURealRange@@@Z" )
	BFME_TABLE_SLOT( tableSlot17, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAUIRegion2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot18, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAURegion2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot19, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAUICoord2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot20, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAVCoord2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot21, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAUIRegion3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot22, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAURegion3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot23, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAUICoord3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot24, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAUCoord3DBase@@@Z" )
	BFME_TABLE_SLOT( tableSlot25, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( tableSlot26, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot27, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAM@Z" )
	BFME_TABLE_SLOT( tableSlot28, Gen_009D83D0, "??8Xfer@@UAEAAV0@AA_J@Z" )
	BFME_TABLE_SLOT( tableSlot29, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAI@Z" )
	BFME_TABLE_SLOT( tableSlot30, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAH@Z" )
	BFME_TABLE_SLOT( tableSlot31, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAG@Z" )
	BFME_TABLE_SLOT( tableSlot32, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAF@Z" )
	BFME_TABLE_SLOT( tableSlot33, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAE@Z" )
	BFME_TABLE_SLOT( tableSlot34, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAD@Z" )
	BFME_TABLE_SLOT( tableSlot35, Gen_009D83D0, "??8Xfer@@UAEAAV0@AA_N@Z" )
	BFME_TABLE_SLOT( tableSlot36, Gen_009D83D0, "?XferEnum@Xfer@@UAEAAV1@PBDPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot37, Gen_009D83D0, "?XferEnum@XferSave@@UAEXPAXPBXI@Z" )
};
struct Gen009D83D0CallView {
	virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
	virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
	virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
	virtual void xferSnapshot(Snapshot *snapshot) = 0;
	virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0;
	virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
	virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
	virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0;
	virtual void xferUnsignedInt(unsigned int *value) = 0;
};
class BFMECRCWriter: public Gen_009D83D0 {
public:
	BFMECRCWriter(bool full): full(full), crc(0) {}
	bool full; unsigned int crc;
	// These slots differ from the base writer in retail vtable 0x01075B08.
	BFME_TABLE_SLOT( tableSlot03, Gen_009D83D0, "?m@Gen_0006b3a0@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot04, Gen_009D83D0, "?getShouldFade@AudioEventRTS@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot37, Gen_009D83D0, "?XferImpl@XferMD5CRC@@QAEXPAXPBXI@Z" )
};
// The exact parameter-check transfer is currently ledgered with this older
// address-derived class spelling in BfmeConv1705.cpp. Keep its proven callee.
class BfmeXferFW;
class BfmeThingFW { public: void bfmeXferFW(BfmeXferFW *); };
class CRCParameterCheck : public BfmeThingFW {};
extern CRCParameterCheck* TheCRCParameterCheck;
extern bool g_liteCRC, g_xObjectCRC, g_xPartitionCRC, g_xCollisionCRC, g_xShroudCRC, g_xTaintCRC, g_xPlayerCRC, g_xAICRC;
// Global identities are independently anchored by retail initialization tags:
// Partition/Collision/Shroud: stores at 0x0038A23D/0x0038A316/0x0038A2AB
// are followed by their matching The... string tags at +0x13/+0x10/+0x10.
// Taint/PlayerList/AI: The... tags at 0x00079EA4/0x0007A00E/0x00079D1E
// precede addresses 0x012ED5C0/0x012ED748/0x012EF214 passed to initSubsystem.
// BfmeTaintManager is a reconstructed spelling already used by its exact
// world-circle updater (0x008810D0); the registration proves the global name.
struct SystemBase { virtual ~SystemBase(); int pad; };
class PartitionManager: public SystemBase, public Snapshot {};
extern PartitionManager* ThePartitionManager;
class CollisionManager: public SystemBase, public Snapshot {};
extern CollisionManager* TheCollisionManager;
class ShroudManager: public SystemBase, public Snapshot {};
extern ShroudManager* TheShroudManager;
class BfmeTaintManager: public SystemBase, public Snapshot {};
class TaintManager;
extern TaintManager *TheTaintManager;

class PlayerList: public SystemBase, public Snapshot {};
extern PlayerList* ThePlayerList;
class AI: public SystemBase, public Snapshot {};
extern AI* TheAI;
struct ObjectBase { virtual ~ObjectBase(); char pad0[0x5c]; };
struct Object: public ObjectBase, public Snapshot { char pad1[0x24]; Object* next; };
class GameLogic { public: unsigned int getCRC(BfmeByteStream*); char pad[0xa8]; Object* first; };
void setFPMode(); unsigned int GetGameLogicRandomSeedCRC();
unsigned int GameLogic::getCRC(BfmeByteStream* stream) {
	setFPMode();
	BFMECRCWriter writer(g_liteCRC);
	Gen009D83D0CallView *xfer = reinterpret_cast<Gen009D83D0CallView *>(&writer);
	if (stream)
		writer.open(stream);
	if (TheCRCParameterCheck)
		TheCRCParameterCheck->bfmeXferFW(reinterpret_cast<BfmeXferFW *>(&writer));
	if (g_liteCRC || !g_xObjectCRC)
	{
		for (Object *obj = first; obj; obj = obj->next)
			xfer->xferSnapshot(obj);
	}
	unsigned int seed = GetGameLogicRandomSeedCRC();
	xfer->xferUnsignedInt(&seed);
	if (g_liteCRC || !g_xPartitionCRC)
		xfer->xferSnapshot(ThePartitionManager);
	if (g_liteCRC || !g_xCollisionCRC)
		xfer->xferSnapshot(TheCollisionManager);
	if (g_liteCRC || !g_xShroudCRC)
		xfer->xferSnapshot(TheShroudManager);
	if (g_liteCRC || !g_xTaintCRC)
		xfer->xferSnapshot((*reinterpret_cast<BfmeTaintManager **>(&TheTaintManager)));
	if (g_liteCRC || !g_xPlayerCRC)
		xfer->xferSnapshot(ThePlayerList);
	if (g_liteCRC || !g_xAICRC)
		xfer->xferSnapshot(TheAI);
	writer.close();
	return writer.crc;
}
