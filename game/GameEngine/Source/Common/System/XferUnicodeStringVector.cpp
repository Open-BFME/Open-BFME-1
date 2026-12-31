// cl: /DNDEBUG /DWIN32 /D_WINDOWS /D_STLP_USE_STATIC_LIB /MD /EHsc /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/asciistring_thin /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWSaveLoad /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC
#include <vector>

#include "../../../Include/Common/ScalarTypes.h"



#include "../../../../Libraries/Source/string/StringBase.h"

class UnicodeString : private StringBase<unsigned short>
{
public:
    UnicodeString() : StringBase<unsigned short>() {}
    UnicodeString(const UnicodeString &source) : StringBase<unsigned short>(source) {}
    ~UnicodeString() {}
};

struct XferVersion
{
    UnsignedByte m_version;
    UnsignedByte m_currentVersion;
};

class Xfer
{
public:
    virtual ~Xfer();
    virtual Bool isLoading();
    virtual Bool isSaving();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual Xfer &xferVersion(XferVersion &version);
    virtual Xfer &xferTypeName(const char *const &name);
    virtual void slot12();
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
    virtual void xferUnicodeString(UnicodeString &value);
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual Xfer &xferUnsignedInt(UnsignedInt &value);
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

// Raised the way PlayerListXfer.cpp does: built in raw storage and thrown
// through the recorded throw info name.
struct XferExceptionStorage
{
	char *text;
	int tag;
};
// The C++-linkage name is pinned at 0x009F6D00, the import thunk of gen_small/imports_000.cpp.
#pragma comment(linker, "/alternatename:?_CxxThrowException@@YGXPAX0@Z=?ji_009f6d00@@YAXXZ")
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
extern int g_guardTargetTypeThrowInfo;

typedef _STL::vector<UnicodeString> UnicodeStringVector;

// ?xferUnicodeStringVector@@YAPAVXfer@@PAV1@PAV?$vector@VUnicodeString@@V?$allocator@VUnicodeString@@@_STL@@@_STL@@@Z
Xfer *xferUnicodeStringVector(Xfer *xfer, UnicodeStringVector *vector)
{
    XferVersion version;
    version.m_version = 1;
    version.m_currentVersion = 1;
    xfer->xferVersion(version);

    UnsignedInt count = vector->size();
    xfer->xferTypeName("std::vector").xferUnsignedInt(count);

    if (xfer->isSaving())
    {
        UnicodeString *end = vector->end();
        UnicodeString *current = vector->begin();
        while (current != end)
        {
            xfer->xferUnicodeString(*current);
            ++current;
        }
    }
    else
    {
        if (!vector->empty())
        {
            XferExceptionStorage error;
            ((XferException *)&error)->XferException::XferException(4, "Vector must be empty on load");
            _CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
        }

        vector->reserve(count);
        UnicodeString value;
        while (count != 0)
        {
            --count;
            xfer->xferUnicodeString(value);
            vector->push_back(value);
        }
        --count;
    }
    return xfer;
}
