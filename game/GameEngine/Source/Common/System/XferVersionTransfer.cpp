// cl: /DNDEBUG /MD /EHsc /Igame/GameEngine/Source/Common/System
#include "../../../../Libraries/Source/xfer/xfer.h"

void __cdecl operator delete[](void *);

class Rva009D6430XferView
{
public:
    virtual ~Rva009D6430XferView(void);
    virtual void slot01(void);
    virtual bool isStoring(void) const;              // +08
    virtual void slot03(void);
    virtual void slot04(void);
    virtual void slot05(void);
    virtual void slot06(void);
    virtual void slot07(void);
    virtual void slot08(void);
    virtual void slot09(void);
    virtual void slot10(void);
    virtual void slot11(void);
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
    virtual void slot26(void);
    virtual void slot27(void);
    virtual void slot28(void);
    virtual void slot29(void);
    virtual void slot30(void);
    virtual void slot31(void);
    virtual void slot32(void);
    virtual void slot33(void);
    virtual void slot34(void);
    virtual void slot35(void);
    virtual void slot36(void);
    virtual void transfer(void *context, const void *data, unsigned int size); // +94
};

// Retail 0x009D6220 uses the canonical cdecl formatter ABI.
// Inline construction preserves the native exception type and throw graph.
class XferException;

class XferException
{
public:
    XferException(int tag, const char *format, ...);
    XferException(const XferException &that);
    ~XferException(void);
    char *text;
    int tagValue;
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

// The retail XferException copy constructor delegates its text copy to the
// same one-argument helper used by the already matched owner at 0x009D6290.
// Keep that ABI spelling local so this definition emits the existing ILT.
class Rva00065C50Owner
{
    friend class XferException;
    Rva00065C50Owner *attach(void *source);
};

XferException::XferException(const XferException &that)
{
    text = 0;
    ((Rva00065C50Owner *)this)->attach((void *)&that);
}

// Native ThrowInfo unwind at 00040804 routes to this ten-byte destructor.
XferException::~XferException(void)
{
    ::operator delete[](text);
}

Xfer &Xfer::operator==(Version &v)
{
    Rva009D6430XferView *receiver =
        reinterpret_cast<Rva009D6430XferView *>(this);

    // The transfer tag is the four-character constant 'ver', not an address.
    if (receiver->isStoring())
    {
        receiver->transfer(reinterpret_cast<void *>('ver'),
                            &v.data[1], 1);
    }
    else
    {
        unsigned char previousVersion;
        unsigned char loadedVersion;
        unsigned char earliestVersion;
        {
            previousVersion = v.data[1];
            receiver->transfer(reinterpret_cast<void *>('ver'), &v.data[1], 1);
            loadedVersion = v.data[1];
            earliestVersion = v.data[0];
        }
        if (loadedVersion < earliestVersion)
            THROW_XFER_EXCEPTION((2, "Found version %i but the earliest supported is %i",
                                loadedVersion, earliestVersion));
        if (loadedVersion > previousVersion)
            THROW_XFER_EXCEPTION((3, "Don't know how to load version %i (most recent is %i)",
                                loadedVersion, previousVersion));
    }
    return *this;
}
