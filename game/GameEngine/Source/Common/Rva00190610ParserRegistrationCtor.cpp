// Retail 0x00190610: 146-byte PolygonTriggers parser constructor.
// Three args (context/table/label); context at +0x0C; RET12 at 0x0019069F.
// Literal VA0109BF28 and derived vptr0109BFB0 identify the chunk and view,
// but do not establish the original class name. Base vptr is 0107C7D0.
// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringbaseascii/Common /Igame/Libraries/Source/WWVegas/WWLib

#include "AsciiString.h"

// Retail inlines ~AsciiString: temporaries are released by a direct call to
// StringBase<char>::releaseBuffer (0x00887940), not the ??1AsciiString stub.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

// Retail vtable 0x0107C7D0, pinned as _bfmeVftVE (targets/game/reverse/symbols.csv).
extern "C" int _bfmeVftVE[];

extern "C" void __identifier("?bfmeAskCW@@YAEPAX0PAVBfmeTargetCW@@@Z")() throw(...);
// Retail 0x0041579E, recorded as ?bfmeChunkParserVE@@YAXXZ.
static __forceinline void __cdecl bfmeChunkParserVE()
{
    typedef void (__cdecl *Function)();
    reinterpret_cast<Function>(&__identifier("?bfmeAskCW@@YAEPAX0PAVBfmeTargetCW@@@Z"))();
}

class UserParser;
class DataChunkInput;
struct DataChunkInfo;
typedef bool (*BfmeParserCallback)(DataChunkInput &, DataChunkInfo *, void *);

class DataChunkInput
{
public:
    UserParser *registerParser(const AsciiString &name, const AsciiString &label,
        BfmeParserCallback callback, void *userData);
};

class BfmeParserRegistrationVE
{
public:
    BfmeParserRegistrationVE(DataChunkInput *table, AsciiString *name,
        AsciiString *label)
    {
        m_vftable = _bfmeVftVE;
        m_table = table;
        m_parser = table->registerParser(*name, *label,
            (BfmeParserCallback)bfmeChunkParserVE, this);
    }
    ~BfmeParserRegistrationVE();

protected:
    void *m_vftable;
    DataChunkInput *m_table;
    UserParser *m_parser;
};

// Retail dispatch cells contain the deleting destructor and parse callback.
extern void *g_0109BFB0[2];
extern "C" void __identifier("??_GGen_dtor_001906d0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?guard@Rva00190700Guard@@QAE_NPAX0@Z")() throw(...);
extern "C" void *__identifier("?g_0109BFB0@@3PAPAXA")[2] =
{
    (void *)__identifier("??_GGen_dtor_001906d0@@UAEPAXI@Z"), (void *)__identifier("?guard@Rva00190700Guard@@QAE_NPAX0@Z")
};

class Rva00190610ParserRegistration : public BfmeParserRegistrationVE
{
public:
    Rva00190610ParserRegistration(void *context, DataChunkInput *table,
        AsciiString *labelOverride);

private:
    void *m_0c;
};

Rva00190610ParserRegistration::Rva00190610ParserRegistration(
    void *context, DataChunkInput *table, AsciiString *labelOverride)
    : BfmeParserRegistrationVE(table,
        (AsciiString *)&AsciiString("PolygonTriggers"),
        labelOverride ? labelOverride : &AsciiString::TheEmptyString)
{
    Rva00190610ParserRegistration *self = this;
    self->m_0c = context;
    self->m_vftable = g_0109BFB0;
}
