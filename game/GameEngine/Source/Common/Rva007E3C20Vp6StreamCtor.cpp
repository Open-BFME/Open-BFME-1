// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// ??0Rva007E3C20Vp6Stream@@QAE@HH@Z
// Open-BFME: VP6 stream constructor, retail 0x007E3B40, 144 bytes.
//
// Identity: the body installs vtable 0x01128DA8 (pinned
// ??_7Rva007E3C20Vp6Stream@@6B@), the same vtable the landed destructor
// 0x007E3C20 stores; the field extent (+0x14..+0x60) and the +0x1C member
// match that destructor's layout. The only caller, 0x007E5080, reaches this
// body through ILT 0x0001A2FD. Base is the Gen_0081E480 class (ctor 0x0081E480,
// the lone EH unwind state); the +0x1C member is built by the zeroing
// constructor 0x007E3430 through ILT 0x0003B115.
//
// Shape: every member initialised in declaration order. MSVC hoists the three
// stores of 1 and keeps -1 in ECX across +0x48/+0x4C, which defers the SEH
// chain reload past them exactly as retail does; the reordered or volatile
// spellings of earlier attempts did not.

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
    Gen_0081E480(int first, int second);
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

// real, already-matched zeroing constructor (R2ZeroingConstructors.cpp)
class Rva007E3430
{
public:
    Rva007E3430(void);

private:
    int m_word0;
    int m_word1;
    int m_word2;
    int m_word3;
};

class Rva007E3C20Vp6Stream : public Gen_0081E480
{
public:
    Rva007E3C20Vp6Stream(int first, int second);
    virtual ~Rva007E3C20Vp6Stream(void);

private:
    void *m_at14;
    void *m_at18;
    Rva007E3430 m_parser;
    void *m_at2c;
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

Rva007E3C20Vp6Stream::Rva007E3C20Vp6Stream(int first, int second)
    : Gen_0081E480(first, second),
      m_at14(0),
      m_at18(0),
      m_at2c(0),
      m_at30(0),
      m_at34(0),
      m_at38(0),
      m_at3c(0),
      m_at40(0),
      m_at44(1),
      m_at48(-1),
      m_at4c(-1),
      m_at50(0),
      m_at54(0),
      m_at58(0),
      m_at5c(1),
      m_at60(1)
{
}
