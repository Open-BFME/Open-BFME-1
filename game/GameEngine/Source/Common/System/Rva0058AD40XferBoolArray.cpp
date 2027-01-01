// cl: /DNDEBUG /MD /O2
// Calls through Xfer slots 29 and 35 match operator==(unsigned int&) and
// operator==(bool&), then the function transfers twelve booleans. Its name
// keeps RVA 0x0058AD40 because the body has no proven semantic owner.
#include "../../../../Libraries/Source/xfer/xfer.h"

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

Xfer &__cdecl xferBoolArray12Rva0058AD40(Xfer &xfer, bool *values)
{
	unsigned int version = 12;
	xfer == version;
	if (version != 12)
	{
		THROW_XFER_EXCEPTION((0, 0));
	}

	unsigned int index = 0;
	do
	{
		xfer == values[index];
		++index;
	}
	while (index < 12);

	return xfer;
}
