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
// 0x0010C100 is the 25-byte virtual-slot-0x90 forwarder (ledger:
// ?Rva0010C100@@YAXPAVMidVirtualSlot90Receiver@@PAX@Z); the receiver type is
// spelled the way the other forwarder callers spell it.
class MidVirtualSlot90Receiver
{
};
void __cdecl Rva0010C100(MidVirtualSlot90Receiver *receiver, void *target);

extern "C" Xfer &__cdecl xferGuardTargetTypes(Xfer &xfer, int (&targets)[2])
{
	int remaining = 2;
	unsigned int version = remaining;
	xfer == version;
	if (version != 2)
	{
		THROW_XFER_EXCEPTION((0, 0));
	}

	int *target = targets;
	do
	{
		Rva0010C100(reinterpret_cast<MidVirtualSlot90Receiver *>(&xfer), target);
		++target;
	}
	while (--remaining != 0);

	return xfer;
}
