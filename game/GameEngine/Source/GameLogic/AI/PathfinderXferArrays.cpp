// cl: /DNDEBUG /MD /O2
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
class Xfer; class MidVirtualSlot90Receiver;
Xfer & __cdecl Rva0010C3C0(MidVirtualSlot90Receiver *receiver, void *target);

extern "C" Xfer &__cdecl xferRva003D6CB0(Xfer &xfer, int (&targets)[512])
{
	int remaining = 512;
	unsigned int version = remaining;
	xfer == version;
	if (version != 512)
	{
		THROW_XFER_EXCEPTION((0, 0));
	}

	int *target = targets;
	do
	{
		Rva0010C3C0((MidVirtualSlot90Receiver *)&xfer, target);
		++target;
	}
	while (--remaining != 0);

	return xfer;
}

extern "C" Xfer &__cdecl xferRva003D6D40(Xfer &xfer, float (&targets)[64])
{
	int remaining = 64;
	unsigned int version = remaining;
	xfer == version;
	if (version != 64)
	{
		THROW_XFER_EXCEPTION((0, 0));
	}

	float *target = targets;
	do
	{
		xfer == *target;
		++target;
	}
	while (--remaining != 0);

	return xfer;
}
