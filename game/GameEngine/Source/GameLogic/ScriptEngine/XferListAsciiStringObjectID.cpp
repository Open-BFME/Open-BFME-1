// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Open-BFME: xferListAsciiStringObjectID, retail 0x00344750.

#define _STLP_NO_EXCEPTIONS 1
#include <list>
#include "../../../../Libraries/Source/string/StringBase.h"

#include "../../../Include/Common/ScalarTypes.h"



struct XferVersion
{
	UnsignedByte m_version;
	UnsignedByte m_currentVersion;
	unsigned short m_padding;
};

#include "ascii_string.h"

class Xfer
{
public:
	virtual ~Xfer(void);
	virtual Bool isLoading(void);
	virtual Bool isSaving(void);
	virtual void slot03(void);
	virtual void slot04(void);
	virtual void slot05(void);
	virtual void slot06(void);
	virtual void slot07(void);
	virtual void slot08(void);
	virtual void slot09(void);
	virtual Xfer &xferVersion(XferVersion *version);
	virtual Xfer &xferTypeName(const char *const &name);
	virtual void slot12(void);
	virtual void slot13(void);
	virtual void slot14(void);
	virtual void slot15(void);
	virtual void slot16(void);
	virtual void slot17(void);
	virtual void slot18(void);
	virtual void slot19(void);
	virtual void slot20(void);
	virtual void slot21(void);
	virtual void slot22(void);
	virtual void slot23(void);
	virtual void slot24(void);
	virtual void slot25(void);
	virtual Xfer &xferAsciiString(AsciiString *value);
	virtual void slot27(void);
	virtual void slot28(void);
	virtual Xfer &xferUnsignedShort(UnsignedInt *value);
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
 class MidVirtualSlot90Receiver;
extern Xfer & __cdecl Rva0010C3C0(MidVirtualSlot90Receiver *xfer, void *value);

typedef _STL::pair<AsciiString, int> AsciiStringObjectIDPair;
typedef _STL::list<AsciiStringObjectIDPair> ListAsciiStringObjectID;

// ?xferListAsciiStringObjectID@@YAPAVXfer@@PAV1@PAV?$list@U?$pair@VAsciiString@@H@_STL@@V?$allocator@U?$pair@VAsciiString@@H@_STL@@@2@@_STL@@@Z
Xfer *xferListAsciiStringObjectID(
	Xfer *xfer, ListAsciiStringObjectID *list)
{
	XferVersion version;
	version.m_version = 1;
	version.m_currentVersion = 1;
	xfer->xferVersion(&version);

	UnsignedInt count = list->size();
	xfer->xferTypeName("std::list").xferUnsignedShort(&count);

	if (xfer->isSaving())
	{
		ListAsciiStringObjectID::_Node *sentinel = list->_M_node._M_data;
		ListAsciiStringObjectID::_Node *node =
			(ListAsciiStringObjectID::_Node *)sentinel->_M_next;
		while (node != sentinel)
		{
			AsciiStringObjectIDPair *pair = &node->_M_data;
			Rva0010C3C0(
				(MidVirtualSlot90Receiver *)&xfer->xferAsciiString(&pair->first),
				(int *)&pair->second);
			node = (ListAsciiStringObjectID::_Node *)node->_M_next;
		}
	}
	else
	{
		if (!list->empty())
		{
			THROW_XFER_EXCEPTION((4, "List must be empty on load"));
		}

		AsciiStringObjectIDPair newPair;
		while (count != 0)
		{
			--count;
			Rva0010C3C0(
				(MidVirtualSlot90Receiver *)&xfer->xferAsciiString(&newPair.first),
				(int *)&newPair.second);
			list->push_back(newPair);
		}
		--count;
	}
	return xfer;
}
