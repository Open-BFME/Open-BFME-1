// cl: /DNDEBUG /MD /O2
#include "../../../Libraries/Source/xfer/xfer.h"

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

extern "C" Xfer &__cdecl xferThreeInts(Xfer &xfer, int (&targets)[3])
{
	int remaining = 3;
	unsigned int version = remaining;
	xfer == version;
	if (version != 3)
	{
		THROW_XFER_EXCEPTION((0, 0));
	}

	int *target = targets;
	do
	{
		xfer == *target;
		++target;
	}
	while (--remaining != 0);

	return xfer;
}

// retail 0x009D6900
void Rva009D6900( Xfer &xfer )
{
	int targets[3];
	xferThreeInts( xfer, targets );
}
