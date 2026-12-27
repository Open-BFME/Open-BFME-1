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
class Rva009D8630BlockWriter {
public:
	Rva009D8630BlockWriter();
	virtual ~Rva009D8630BlockWriter();
	virtual void slot1()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("?IsLoading@Xfer@@UBE_NXZ");
		(this->*call.member)();
	}
	virtual void slot2()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("?get@Rva0006B390True@@QBE_NXZ");
		(this->*call.member)();
	}
	virtual void slot3()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("?IsCRC@Xfer@@UBE_NXZ");
		(this->*call.member)();
	}
	virtual void slot4()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("?IsLightCRC@Xfer@@UBE_NXZ");
		(this->*call.member)();
	}
	virtual int beginBlock(const char *name);
	virtual void slot6()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("?endBlock@XferSave@@UAEXXZ");
		(this->*call.member)();
	}
	virtual void slot7()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("?method@Rva009D6E00@@UAEXI@Z");
		(this->*call.member)();
	}
	virtual void slot8()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("?SkipBadBlock@Xfer@@UAEXAAVSnapshot@@I@Z");
		(this->*call.member)();
	}
	virtual void slot9()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z");
		(this->*call.member)();
	}
	virtual void slot10()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAVVersion@0@@Z");
		(this->*call.member)();
	}
	virtual void slot11()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("?rva009D7DE0@XferSave@@UAEAAV1@AAUXferReservedTag@@@Z");
		(this->*call.member)();
	}
	virtual void xferSnapshot(Snapshot *snapshot)
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(Snapshot *); } call;
		call.symbol = &__identifier("?bfmeAttach@Gen009D6E10@@QAEPAV1@PAVBfmePeer@@@Z");
		(this->*call.member)(snapshot);
	}
	virtual void slot13()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAURGBAColorInt@@@Z");
		(this->*call.member)();
	}
	virtual void slot14()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAURGBAColorReal@@@Z");
		(this->*call.member)();
	}
	virtual void slot15()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAURGBColor@@@Z");
		(this->*call.member)();
	}
	virtual void slot16()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAURealRange@@@Z");
		(this->*call.member)();
	}
	virtual void slot17()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAUIRegion2D@@@Z");
		(this->*call.member)();
	}
	virtual void slot18()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAURegion2D@@@Z");
		(this->*call.member)();
	}
	virtual void slot19()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAUICoord2D@@@Z");
		(this->*call.member)();
	}
	virtual void slot20()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAVCoord2D@@@Z");
		(this->*call.member)();
	}
	virtual void slot21()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAUIRegion3D@@@Z");
		(this->*call.member)();
	}
	virtual void slot22()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAURegion3D@@@Z");
		(this->*call.member)();
	}
	virtual void slot23()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAUICoord3D@@@Z");
		(this->*call.member)();
	}
	virtual void slot24()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAUCoord3DBase@@@Z");
		(this->*call.member)();
	}
	virtual void slot25()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAVUnicodeString@@@Z");
		(this->*call.member)();
	}
	virtual void slot26()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAVAsciiString@@@Z");
		(this->*call.member)();
	}
	virtual void slot27()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAM@Z");
		(this->*call.member)();
	}
	virtual void slot28()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AA_J@Z");
		(this->*call.member)();
	}
	virtual void xferUnsignedInt(unsigned int *value)
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(unsigned int *); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAI@Z");
		(this->*call.member)(value);
	}
	virtual void slot30()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAH@Z");
		(this->*call.member)();
	}
	virtual void slot31()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAG@Z");
		(this->*call.member)();
	}
	virtual void slot32()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAF@Z");
		(this->*call.member)();
	}
	virtual void slot33()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAE@Z");
		(this->*call.member)();
	}
	virtual void slot34()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AAD@Z");
		(this->*call.member)();
	}
	virtual void slot35()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("??8Xfer@@UAEAAV0@AA_N@Z");
		(this->*call.member)();
	}
	virtual void slot36()
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
		call.symbol = &__identifier("?XferEnum@Xfer@@UAEAAV1@PBDPAXI@Z");
		(this->*call.member)();
	}
	virtual void xferEnum(void *context, const void *bytes, unsigned int count)
	{
		union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(void *, const void *, unsigned int); } call;
		call.symbol = &__identifier("?XferEnum@XferSave@@UAEXPAXPBXI@Z");
		(this->*call.member)(context, bytes, count);
	}
	__forceinline bool open(BfmeByteStream*a1)
	{
		union { void (*symbol)(); bool (Rva009D8630BlockWriter::*member)(BfmeByteStream*); } call;
		call.symbol = &__identifier("?bfmeActivate@Gen009D6300@@QAE_NPAX@Z");
		return (this->*call.member)(a1);
	}
 __forceinline void close()
 {
     union { void (*symbol)(); void (Rva009D8630BlockWriter::*member)(); } call;
     call.symbol = &__identifier("?bfmeClose@Gen009D6DD0@@QAEXXZ");
     (this->*call.member)();
 }
private: char data[0x3c];
};
class BFMECRCWriter: public Rva009D8630BlockWriter {
public:
	BFMECRCWriter(bool full): full(full), crc(0) {}
	// These slots differ from the base writer in retail vtable 0x01075B08.
	virtual void slot3()
	{
		union { void (*symbol)(); void (BFMECRCWriter::*member)(); } call;
		call.symbol = &__identifier("?m@Gen_0006b3a0@@QAE_NXZ");
		(this->*call.member)();
	}
	virtual void slot4()
	{
		union { void (*symbol)(); void (BFMECRCWriter::*member)(); } call;
		call.symbol = &__identifier("?getShouldFade@AudioEventRTS@@QBE_NXZ");
		(this->*call.member)();
	}
	virtual int beginBlock(const char *name)
	{
		union { void (*symbol)(); int (BFMECRCWriter::*member)(const char *); } call;
		call.symbol = &__identifier("?beginBlock@Rva009D8630BlockWriter@@UAEHPBD@Z");
		return (this->*call.member)(name);
	}
	virtual void slot11()
	{
		union { void (*symbol)(); void (BFMECRCWriter::*member)(); } call;
		call.symbol = &__identifier("?rva009D7DE0@XferSave@@UAEAAV1@AAUXferReservedTag@@@Z");
		(this->*call.member)();
	}
	// Final slot +0x94 is the recovered rotate/add accumulator at 0x009D6330.
	virtual void xferEnum(void *context, const void *bytes, unsigned int count)
	{
		union { void (*symbol)(); void (BFMECRCWriter::*member)(void *, const void *, unsigned int); } call;
		call.symbol = &__identifier("?XferImpl@XferMD5CRC@@QAEXPAXPBXI@Z");
		(this->*call.member)(context, bytes, count);
	}
	bool full; unsigned int crc;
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
	Rva009D8630BlockWriter *xfer = &writer;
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
