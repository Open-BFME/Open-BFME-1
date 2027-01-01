// cl: /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include/Common /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
#include "xfer.h"
#include "ascii_string.h"
#include "unicode_string.h"
#include "snapshot.h"
#include "../math/MathCoord3D.h"
#include "../math/MathCoord2D.h"
#include "icoord.h"
#include "region.h"
#include "color.h"

Xfer::Xfer()
{
}

Xfer::~Xfer()
{
}

bool Xfer::IsLoading() const
{
    return false;
}

bool Xfer::IsStoring() const
{
    return false;
}

bool Xfer::IsCRC() const
{
    return false;
}

bool Xfer::IsLightCRC() const
{
    return false;
}

void Xfer::SkipBadBlock(Snapshot &snapshot, unsigned int size)
{
}

// Slot 37 takes a packed transfer tag, or zero for continuation data.
Xfer &Xfer::operator==(char &c)
{
    xferSlot37((const char *)'byte', &c, 1);
    return *this;
}

Xfer &Xfer::operator==(unsigned char &c)
{
    xferSlot37((const char *)'ubyt', &c, 1);
    return *this;
}

Xfer &Xfer::operator==(short &s)
{
    xferSlot37((const char *)'shrt', &s, 2);
    return *this;
}

Xfer &Xfer::operator==(unsigned short &s)
{
    xferSlot37((const char *)'usht', &s, 2);
    return *this;
}

Xfer &Xfer::operator==(int &i)
{
    xferSlot37((const char *)'int', &i, 4);
    return *this;
}

Xfer &Xfer::operator==(unsigned int &i)
{
    xferSlot37((const char *)'uint', &i, 4);
    return *this;
}

Xfer &Xfer::operator==(float &f)
{
    xferSlot37((const char *)'real', &f, 4);
    return *this;
}

Xfer &Xfer::operator==(__int64 &i)
{
    xferSlot37((const char *)'i64', &i, 8);
    return *this;
}

Xfer &Xfer::operator==(bool &b)
{
    xferSlot37((const char *)'bool', &b, 1);
    return *this;
}

Xfer &Xfer::operator==(Snapshot &snapshot)
{
    snapshot.DoXfer(*this);
    return *this;
}

Xfer &Xfer::operator==(Coord3DBase& v)
{
    xferSlot37((const char *)'c3d', 0, 0);
    xferSlot37(0, &v, 12);
    return *this;
}

Xfer &Xfer::operator==(ICoord3D& v)
{
    xferSlot37((const char *)'ic3d', 0, 0);
    xferSlot37(0, &v, 12);
    return *this;
}

Xfer &Xfer::operator==(Region3D& v)
{
    xferSlot37((const char *)'r3d', 0, 0);
    xferSlot37(0, &v.x_min, 12);
    xferSlot37(0, &v.x_max, 12);
    return *this;
}

Xfer &Xfer::operator==(IRegion3D& v)
{
    xferSlot37((const char *)'ir3d', 0, 0);
    xferSlot37(0, &v.x_min, 12);
    xferSlot37(0, &v.x_max, 12);
    return *this;
}

Xfer &Xfer::operator==(Coord2D& v)
{
    xferSlot37((const char *)'c2d', 0, 0);
    xferSlot37(0, &v, 8);
    return *this;
}

Xfer &Xfer::operator==(ICoord2D& v)
{
    xferSlot37((const char *)'ic2d', 0, 0);
    xferSlot37(0, &v, 8);
    return *this;
}

Xfer &Xfer::operator==(Region2D& v)
{
    xferSlot37((const char *)'r2d', 0, 0);
    xferSlot37(0, &v.x_min, 8);
    xferSlot37(0, &v.x_max, 8);
    return *this;
}

Xfer &Xfer::operator==(IRegion2D& v)
{
    xferSlot37((const char *)'ir2d', 0, 0);
    xferSlot37(0, &v.x_min, 8);
    xferSlot37(0, &v.x_max, 8);
    return *this;
}

Xfer &Xfer::operator==(RealRange& v)
{
    xferSlot37((const char *)'rnge', 0, 0);
    xferSlot37(0, &v, 8);
    return *this;
}

Xfer &Xfer::operator==(RGBColor& v)
{
    xferSlot37((const char *)'rgb', 0, 0);
    xferSlot37(0, &v, 12);
    return *this;
}

Xfer &Xfer::operator==(RGBAColorReal& v)
{
    xferSlot37((const char *)'rgbr', 0, 0);
    xferSlot37(0, &v, 16);
    return *this;
}

Xfer &Xfer::operator==(RGBAColorInt& v)
{
    xferSlot37((const char *)'rgbi', 0, 0);
    xferSlot37(0, &v, 16);
    return *this;
}

void Xfer::Version1()
{
    Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    *this == v;
}

Xfer &Xfer::XferRawBytes(void *data, unsigned int size)
{
    if (size == 0 || data != 0)
    {
        xferSlot37((const char *)'raw', &size, 4);
        xferSlot37(0, data, size);
    }
    return *this;
}

void __cdecl operator delete[](void *);

// Retail 0x009D6220 uses the canonical cdecl formatter ABI.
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
    if (IsStoring())
    {
        xferSlot37((const char *)'ver', &v.data[1], 1);
    }
    else
    {
        const unsigned char previousVersion = v.data[1];
        xferSlot37((const char *)'ver', &v.data[1], 1);
        const unsigned char loadedVersion = v.data[1];
        const unsigned char earliestVersion = v.data[0];
        if (loadedVersion < earliestVersion)
            THROW_XFER_EXCEPTION((2, "Found version %i but the earliest supported is %i",
                                loadedVersion, earliestVersion));
        if (loadedVersion > previousVersion)
            THROW_XFER_EXCEPTION((3, "Don't know how to load version %i (most recent is %i)",
                                loadedVersion, previousVersion));
    }
    return *this;
}

// Retail 0x009D67B0 includes the complete four-entry switch table.
Xfer &Xfer::XferEnum(const char *name, void *data, unsigned int size)
{
    if (size == 0 || size > 4)
        THROW_XFER_EXCEPTION((4, 0));
    switch (size)
    {
    case 1:
        xferSlot37((const char *)'enu1', data, 1);
        break;
    case 2:
        xferSlot37((const char *)'enu2', data, 2);
        break;
    case 3:
        xferSlot37((const char *)'enu3', data, 3);
        break;
    case 4:
        xferSlot37((const char *)'enu4', data, 4);
        break;
    }
    return *this;
}

#undef THROW_XFER_EXCEPTION

Xfer &Xfer::operator==(AsciiString &as)
{
    StringBase<char> &text = as;
    if (IsStoring())
    {
        int length = text.getLength();
        if (length >= 255)
        {
            unsigned char marker = 255;
            xferSlot37((const char *)'astr', &marker, 1);
            xferSlot37(0, &length, 4);
        }
        else
            xferSlot37((const char *)'astr', &length, 1);
        xferSlot37(0, const_cast<char *>(as.str()), length);
    }
    else
    {
        int length = 0;
        xferSlot37((const char *)'astr', &length, 1);
        if (length == 255)
            xferSlot37(0, &length, 4);
        if (length != 0)
        {
            xferSlot37(0, text.getBufferForRead(length), length);
            text.getBufferForRead(length)[length] = 0;
        }
        else
            text.clear();
    }
    return *this;
}

Xfer &Xfer::operator==(UnicodeString &us)
{
    StringBase<unsigned short> &text = reinterpret_cast<StringBase<unsigned short> &>(us);
    if (IsStoring())
    {
        int length = text.getLength();
        if (length >= 255)
        {
            unsigned char marker = 255;
            xferSlot37((const char *)'ustr', &marker, 1);
            xferSlot37(0, &length, 4);
        }
        else
            xferSlot37((const char *)'ustr', &length, 1);
        xferSlot37(0, const_cast<unsigned short *>(text.str()), length * 2);
    }
    else
    {
        int length = 0;
        xferSlot37((const char *)'ustr', &length, 1);
        if (length == 255)
            xferSlot37(0, &length, 4);
        if (length != 0)
        {
            xferSlot37(0, text.getBufferForRead(length), length * 2);
            text.getBufferForRead(length)[length] = 0;
        }
        else
            text.clear();
    }
    return *this;
}
