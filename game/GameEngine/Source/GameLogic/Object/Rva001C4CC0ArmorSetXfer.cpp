// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeLookupA@@YAHPAX@Z=?getSingleBitFromName@?$BitFlags@$0ED@@@SAHPBD@Z")
// stlport

struct Rva001C4CC0Version
{
	unsigned char data[2];
	unsigned char padding[2];
};

class AsciiString;

class Rva001C4CC0XferView
{
public:
	virtual void slot00();
	virtual bool IsLoading();
	virtual bool IsStoring();
	virtual bool IsCRC();
	virtual bool IsLightCRC();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual Rva001C4CC0XferView &xferUser(void *, unsigned int);
	virtual Rva001C4CC0XferView &xferVersion(Rva001C4CC0Version &);
	virtual void slot11();
	virtual void xferSnapshot(void *);
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual Rva001C4CC0XferView &xferAsciiString(AsciiString &);
	virtual void slot27();
	virtual void slot28();
	virtual Rva001C4CC0XferView &xferUnsignedInt(unsigned int &);
	virtual Rva001C4CC0XferView &xferInt(int &);
	virtual Rva001C4CC0XferView &xferUnsignedShort(unsigned short &);
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual Rva001C4CC0XferView &xferBool(bool &);
};

class Xfer;

template <unsigned int NUMBITS>
class BitFlags
{
public:
	void xfer(Xfer *xfer);
};

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString() { m_data = 0; }
	BFMERetailAsciiString(const char *text);
	~BFMERetailAsciiString() { releaseBuffer(); }

	void *m_data;

private:
	void releaseBuffer();
};

struct Rva001C4CC0FormattedText
{
	char *text;
	int tag;
};

#ifndef _STLP_BITSET_H
namespace _STL
{
template <class _Dummy>
class _Bs_G
{
public:
	static unsigned char _S_bit_count[256];
};
}
#endif
extern int g_bfmeTableDJa[];
class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};

// The XferException throw record at VA 0x011DFE5C is recorded as
// ?g_guardTargetTypeThrowInfo@@3HA. A throw expression would mint the compiler's
// private name for it, so the exception is built in eight bytes of stack
// storage and thrown through the recorded name.
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
extern int g_guardTargetTypeThrowInfo;
struct XferErrorStorage { char *text; int tag; };
#define THROW_XFER_EXCEPTION(args) do { XferErrorStorage xferErrorStorage; \
	((XferException *)&xferErrorStorage)->XferException::XferException args; \
	_CxxThrowException(&xferErrorStorage, &g_guardTargetTypeThrowInfo); } while (0)
extern int __cdecl bfmeLookupA(void *name);

// Retail calls BitFlags<N>::xfer through the ILT thunk at RVA 0x42ac3, so the
// thunk address is what the code actually references.
extern "C" void __identifier("?xfer@?$BitFlags@$0L@@@QAEXPAVXfer@@@Z")() throw(...);

class Rva001C4CC0
{
public:
	void xfer(Rva001C4CC0XferView *xfer);

	unsigned int bits;
};

// ?xfer@Rva001C4CC0@@QAEXPAVRva001C4CC0XferView@@@Z
void Rva001C4CC0::xfer(Rva001C4CC0XferView *xfer)
{
	Rva001C4CC0Version version;
	version.data[0] = 1;
	version.data[1] = 1;
	xfer->xferVersion(version);
	if (xfer->IsLightCRC())
	{
		typedef void (BitFlags<11>::*Fn)(Xfer *);
		union { void (*fn)(); Fn call; } u = { __identifier("?xfer@?$BitFlags@$0L@@@QAEXPAVXfer@@@Z") };
		(reinterpret_cast<BitFlags<11> *>(this)->*u.call)(reinterpret_cast<Xfer *>(xfer));
		return;
	}

	if (xfer->IsStoring())
	{
		const unsigned char *cursor = reinterpret_cast<const unsigned char *>(this);
		const unsigned char *end = cursor + 4;
		int total = 0;
		while (cursor < end)
		{
			total += _STL::_Bs_G<bool>::_S_bit_count[*cursor];
			++cursor;
		}
		int checksum = total;
		xfer->xferInt(checksum);

		for (int bit = 0; bit < 11; ++bit)
		{
			if ((bits & (1 << (bit & 31))) != 0)
			{
				const char *name = reinterpret_cast<const char *>(g_bfmeTableDJa[bit]);
				if (name != 0)
				{
					BFMERetailAsciiString string(name);
					xfer->xferAsciiString(reinterpret_cast<AsciiString &>(string));
					--checksum;
				}
			}
		}
	}
	else
	{
		bits = 0;
		int count;
		xfer->xferInt(count);
		BFMERetailAsciiString string;
		for (int bit = 0; bit < count; ++bit)
		{
			xfer->xferAsciiString(reinterpret_cast<AsciiString &>(string));
			void *data = string.m_data;
			void *lookupName;
			if (data != 0)
				lookupName = reinterpret_cast<unsigned char *>(data) + 8;
			else
				lookupName = "";
			int flag = bfmeLookupA(lookupName);
			if (flag < 0)
			{
				THROW_XFER_EXCEPTION((0, 0));
			}
			bits |= 1 << (flag & 31);
		}
	}
}
