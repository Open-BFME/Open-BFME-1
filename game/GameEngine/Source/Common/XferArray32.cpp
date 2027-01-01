// cl: /DNDEBUG /MD /O2
#include "../../../Libraries/Source/xfer/xfer.h"

struct XferTriple32
{
	int a;
	int b;
	int c;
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
extern "C" void __cdecl __identifier("?xferListAsciiStringObjectID@@YAPAVXfer@@PAV1@PAV?$list@U?$pair@VAsciiString@@H@_STL@@V?$allocator@U?$pair@VAsciiString@@H@_STL@@@2@@_STL@@@Z")(Xfer *xfer, void *target);
#define gen00344750 __identifier("?xferListAsciiStringObjectID@@YAPAVXfer@@PAV1@PAV?$list@U?$pair@VAsciiString@@H@_STL@@V?$allocator@U?$pair@VAsciiString@@H@_STL@@@2@@_STL@@@Z")
extern "C" void __cdecl __identifier("?Rva000D7010XferScienceVector@@YAPAVXfer@@PAV1@PAV?$vector@W4ScienceType@@V?$allocator@W4ScienceType@@@_STL@@@_STL@@@Z")(Xfer *xfer, void *target);
#define gen000d7010 __identifier("?Rva000D7010XferScienceVector@@YAPAVXfer@@PAV1@PAV?$vector@W4ScienceType@@V?$allocator@W4ScienceType@@@_STL@@@_STL@@@Z")

extern "C" Xfer &__cdecl xferRva00347BB0(Xfer &xfer, int (&targets)[32])
{
	int remaining = 32;
	unsigned int version = remaining;
	xfer == version;
	if (version != 32)
	{
		THROW_XFER_EXCEPTION((0, 0));
	}

	int *target = targets;
	do
	{
		gen00344750(&xfer, target);
		++target;
	}
	while (--remaining != 0);

	return xfer;
}

extern "C" Xfer &__cdecl xferRva00347C40(Xfer &xfer, XferTriple32 (&targets)[32])
{
	int remaining = 32;
	unsigned int version = remaining;
	xfer == version;
	if (version != 32)
	{
		THROW_XFER_EXCEPTION((0, 0));
	}

	XferTriple32 *target = targets;
	do
	{
		gen000d7010(&xfer, target);
		++target;
	}
	while (--remaining != 0);

	return xfer;
}
