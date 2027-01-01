// cl: /DNDEBUG /MD /EHsc
//
// StealthUpdate::xfer, retail RVA 0x002AC200.
// The base UpdateModule transfer, light-CRC guard, disguise-template lookup,
// and the seven trailing bool transfers identify this serializer.

#include "../../../../../Libraries/Source/xfer/xfer.h"

#include "../../../../Include/Common/ScalarTypes.h"


struct XferVersionView : Xfer::Version
{
	XferVersionView(unsigned char first, unsigned char current)
	{
		data[0] = first;
		data[1] = current;
	}
};

class UpdateModule
{
protected:
	virtual void xfer(Xfer *xfer);

	unsigned char m_base[0x1C];
};

template <typename T>
class StringBase
{
private:
	friend class AsciiString;
	StringBase(const StringBase<T> &source);
private:
	void releaseBuffer(void);
};

class AsciiString
{
public:
	static AsciiString TheEmptyString;

	AsciiString(const AsciiString &that)
	{
		// AsciiString is the one-pointer StringBase<char> view used by the
		// retail copy constructor at 0x00887B60.
		((StringBase<char> *)this)->StringBase<char>::StringBase(
			*(const StringBase<char> *)&that);
	}

	~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

	bool isEmpty() const
	{
		const StringHeader *header = *(const StringHeader * const *)this;
		return header == 0 || header->length == 0;
	}

private:
	struct StringHeader
	{
		int referenceCount;
		unsigned short length;
		unsigned short capacity;
	};

	void *m_data;
};

class ThingTemplate
{
public:
	const AsciiString &getName() const
	{
		return *(const AsciiString *)((const char *)this + 0x20);
	}
};

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

class ThingFactory;

extern ThingFactory *TheThingFactory;

struct BfmeFormattedText
{
	char *text;
	int tag;
};

class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};

class StealthUpdate : public UpdateModule
{
protected:
	virtual void xfer(Xfer *xfer);

private:
	UnsignedInt m_stealthAllowedFrame;
	UnsignedInt m_detectionExpiresFrame;
	UnsignedInt m_nextBlackMarketCheckFrame;
	bool m_enabled;
	bool m_unknown2D;
	bool m_unknown2E;
	bool m_unknown2F;
	bool m_unknown30;
	unsigned char m_pad31[3];
	Int m_disguiseAsPlayerIndex;
	const ThingTemplate *m_disguiseAsTemplate;
	UnsignedInt m_disguiseTransitionFrames;
	bool m_disguiseHalfpointReached;
	bool m_transitioningToDisguise;
	bool m_disguised;
};

// The throw pushes retail's ThrowInfo 0x011DFE5C, which the data ledger owns
// as g_guardTargetTypeThrowInfo; `throw XferException` would reference a fresh
// __TI1 COMDAT the DIR32 gate refuses, so construct in place and call the
// throw helper (as GameLogicDoXfer.cpp does).
extern int g_guardTargetTypeThrowInfo;
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
struct Rva002AC200ErrorStorage
{
	char *text;
	int tag;
};

extern void j_000044c1();

// ?xfer@StealthUpdate@@MAEXPAVXfer@@@Z
// Retail reaches UpdateModule::xfer through ILT 0x000044C1, so the base call
// binds to that thunk instead of emitting a private UpdateModule::xfer.
// @ai-edited
void StealthUpdate::xfer(Xfer *xfer)
{
	union { void (*raw)(); void (UpdateModule::*method)(Xfer *); } base;
	base.raw = j_000044c1;
	(static_cast<UpdateModule *>(this)->*base.method)(xfer);
	if (xfer->IsLightCRC())
		return;

	XferVersionView version(1, 2);
	*xfer == version;
	*xfer == m_stealthAllowedFrame;
	*xfer == m_detectionExpiresFrame;
	if (version.data[1] >= 2)
		*xfer == m_nextBlackMarketCheckFrame;
	*xfer == m_enabled;
	*xfer == m_disguiseAsPlayerIndex;

	AsciiString name = m_disguiseAsTemplate != 0
		? m_disguiseAsTemplate->getName()
		: AsciiString::TheEmptyString;
	*xfer == name;
	if (xfer->IsLoading())
	{
		m_disguiseAsTemplate = 0;
		if (!name.isEmpty())
		{
			m_disguiseAsTemplate = reinterpret_cast<BfmeThingFactory *>(TheThingFactory)->findTemplate(name);
			if (m_disguiseAsTemplate == 0)
			{
				Rva002AC200ErrorStorage error;
				((XferException *)&error)->XferException::XferException(5, 0);
				_CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
			}
		}
	}

	*xfer == m_disguiseTransitionFrames;
	*xfer == m_disguiseHalfpointReached;
	*xfer == m_transitioningToDisguise;
	*xfer == m_disguised;
	*xfer == m_unknown30;
	*xfer == m_unknown2E;
	*xfer == m_unknown2F;
	*xfer == m_unknown2D;
}
