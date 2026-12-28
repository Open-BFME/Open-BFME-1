// ??1Rva007E3C20Vp6Stream@@UAE@XZ
// Open-BFME5: derived stream destructor, retail 0x007E3C20, 217 bytes.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Base is the Gen_0081E480 class (ctor 0x0081E480); its destructor body at
// 0x0081E4B0 stores the same vtable 0x0112D210 and runs last here at EH state
// -1, which is why it is spelled as the base destructor and not as a tail call.
// Callees: bfmeFreeCodecJW on +0x14/+0x18, the +0x2C owner's vslot 1 release,
// operator delete[] on +0x54, TheAudio vslot 0x4C release on +0x5C/+0x60, and
// the Rva007E3450 member destructor on +0x1C.
//
// Shape lever: retail tests +0x54 twice (outer je skips both zero stores,
// inner je skips only the delete[] and the first store). A by-reference
// __forceinline SAFE_DELETE_ARRAY helper inside an outer `if` reproduces it;
// a raw nested if, a local copy, or a barrier all fold the inner test.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva007E4760Noop@@YGXPAX@Z")() throw(...);
extern "C" void __identifier("?bfmeGoCT@BfmeThingCT@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva007E3C00Body@@QBEHXZ")() throw(...);
extern "C" void __identifier("?body@Rva007E4740Body@@QBEHXZ")() throw(...);
extern "C" void __identifier("?body@Rva007E4770Body@@QBEHXZ")() throw(...);
extern "C" void __identifier("?decodeFrame@Rva007E3D30Vp6Stream@@QAEXXZ")() throw(...);
extern "C" void __identifier("?get@Rva007E4750GetOffset3C@@QAEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva007E4780Field@@QBEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva007E4940ChainedFloat@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva0081E4D0DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva007E3C20Vp6Stream@@UAEDABVAsciiString@@H_N@Z")() throw(...);
extern "C" void __identifier("?invokeNext@VirtualSlot10IncrementedMemberCallThunk@@QAEXXZ")() throw(...);
extern "C" void __identifier("?isAtOrAfterPrevious@Rva007E4790@@QBEEXZ")() throw(...);
extern "C" void __identifier("?isBelowTransformed@Rva007E4AA0Threshold@@QBE_NH@Z")() throw(...);
extern "C" void __identifier("?ratio@Rva007E3C10SignedRatio@@QBEHXZ")() throw(...);
extern "C" void __identifier("?setAudio@Rva007E5420Vp6Stream@@QAEHABVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?setValue@Rva007E4950ChainedDword@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?tryAttach@Rva007E47A0Self@@QAE_NPAVRva007E47A0Peer@@@Z")() throw(...);
extern "C" void __identifier("?update@Rva007E4B80Vp6Stream@@QAEHH@Z")() throw(...);
extern "C" void __identifier("?upload@YuvUpload007E3E60@@QAEXXZ")() throw(...);

class Gen_0081E480
{
public:
    virtual ~Gen_0081E480(void);
    int m_count; int m_first; int m_second; int m_flags;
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
};

// real, already-matched member dtor for the parser-shaped slot (Rva007E3450Destructor.cpp)
class Rva007E3450
{
public:
    ~Rva007E3450(void);

private:
    int m_word0;
    int m_word1;
    int m_word2;
    int m_word3;
};

class Rva007E3C20Owner
{
public:
    virtual void spare(void);
    virtual void release(int value);
};

// TheAudio -- real pinned global "?TheAudio@@3PAVAudioManager@@A" at 0x012ED668.
// Only the slot we call (vslot 0x4c) needs a real signature; earlier slots are spares.
class AudioManager
{
public:
    virtual void spare00(void); virtual void spare01(void);
    virtual void spare02(void); virtual void spare03(void);
    virtual void spare04(void); virtual void spare05(void);
    virtual void spare06(void); virtual void spare07(void);
    virtual void spare08(void); virtual void spare09(void);
    virtual void spare0A(void); virtual void spare0B(void);
    virtual void spare0C(void); virtual void spare0D(void);
    virtual void spare0E(void); virtual void spare0F(void);
    virtual void spare10(void); virtual void spare11(void);
    virtual void spare12(void); virtual void release(int value);
};

extern AudioManager *TheAudio;

// real, already-matched codec-state release (BfmeConv2080.cpp)
struct CodecState;
int bfmeFreeCodecJW(CodecState **p);

void operator delete[](void *value);

static __forceinline void rva007E3C20SafeDeleteArray(char *&p)
{
    if (p != 0) {
        delete[] p;
        p = 0;
    }
}

class Rva007E3C20Vp6Stream : public Gen_0081E480
{
public:
    virtual ~Rva007E3C20Vp6Stream(void);

private:
    void *m_at14;
    void *m_at18;
    Rva007E3450 m_parser;
    Rva007E3C20Owner *m_at2c;
    int m_at30;
    int m_at34;
    unsigned char m_at38;
    int m_at3c;
    int m_at40;
    int m_at44;
    int m_at48;
    int m_at4c;
    int m_at50;
    char *m_at54;
    int m_at58;
    int m_at5c;
    int m_at60;
public:
	BFME_TABLE_SLOT( tableSlot01, Gen_0081E480, "?get@Rva0081E4D0DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot02, Gen_0081E480, "?decodeFrame@Rva007E3D30Vp6Stream@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Gen_0081E480, "?upload@YuvUpload007E3E60@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, Gen_0081E480, "?invokeNext@VirtualSlot10IncrementedMemberCallThunk@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, Gen_0081E480, "?isBelowTransformed@Rva007E4AA0Threshold@@QBE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot06, Gen_0081E480, "?update@Rva007E4B80Vp6Stream@@QAEHH@Z" )
	BFME_TABLE_SLOT( tableSlot07, Gen_0081E480, "?bfmeGoCT@BfmeThingCT@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, Gen_0081E480, "?body@Rva007E4740Body@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot09, Gen_0081E480, "?get@Rva007E4750GetOffset3C@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, Gen_0081E480, "?Rva007E4760Noop@@YGXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot11, Gen_0081E480, "?body@Rva007E4770Body@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot12, Gen_0081E480, "?get@Rva007E4780Field@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot13, Gen_0081E480, "?isAtOrAfterPrevious@Rva007E4790@@QBEEXZ" )
	BFME_TABLE_SLOT( tableSlot14, Gen_0081E480, "?tryAttach@Rva007E47A0Self@@QAE_NPAVRva007E47A0Peer@@@Z" )
	BFME_TABLE_SLOT( tableSlot15, Gen_0081E480, "?body@Rva007E3C00Body@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot16, Gen_0081E480, "?ratio@Rva007E3C10SignedRatio@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot17, Gen_0081E480, "?setValue@Rva007E4950ChainedDword@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot18, Gen_0081E480, "?get@Rva007E4940ChainedFloat@@QBEMXZ" )
	BFME_TABLE_SLOT( tableSlot19, Gen_0081E480, "?invoke@Rva007E3C20Vp6Stream@@UAEDABVAsciiString@@H_N@Z" )
	BFME_TABLE_SLOT( tableSlot20, Gen_0081E480, "?setAudio@Rva007E5420Vp6Stream@@QAEHABVAsciiString@@@Z" )
};

Rva007E3C20Vp6Stream::~Rva007E3C20Vp6Stream(void)
{
    if (m_at14 != 0) {
        bfmeFreeCodecJW((CodecState **)&m_at14);
        m_at14 = 0;
    }
    if (m_at18 != 0) {
        bfmeFreeCodecJW((CodecState **)&m_at18);
        m_at18 = 0;
    }
    if (m_at2c != 0) {
        m_at2c->release(1);
        m_at2c = 0;
    }
    if (m_at54 != 0) {
        rva007E3C20SafeDeleteArray(m_at54);
        m_at54 = 0;
    }
    if (m_at5c != 1)
        TheAudio->release(m_at5c);
    if (m_at60 != 1)
        TheAudio->release(m_at60);
}
