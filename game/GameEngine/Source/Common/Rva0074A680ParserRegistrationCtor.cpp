// Retail 0x0074A680: 139-byte GlobalLighting scoped parser constructor.
// Two arguments and RET8; only the 12-byte registration base is present.
// Literal VA01121ACC and derived vptr01121B30 distinguish it from the
// neighboring context-bearing constructors. It does not delete triggers.
// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringbaseascii/Common /Igame/Libraries/Source/WWVegas/WWLib

#include "AsciiString.h"

// Retail inlines ~AsciiString: temporaries are released by a direct call to
// StringBase<char>::releaseBuffer (0x00887940), not the ??1AsciiString stub.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

// Retail vtable 0x0107C7D0, pinned as _bfmeVftVE (targets/game/reverse/symbols.csv);
// dir32_addresses.csv also records ??_7BfmeParserBindingBaseVE@@6B@ for the same address.
extern "C" int _bfmeVftVE[];

extern "C" void __identifier("?bfmeAskCW@@YAEPAX0PAVBfmeTargetCW@@@Z")() throw(...);
// Retail 0x0041579E, recorded as ?bfmeChunkParserVE@@YAXXZ
// (game/GameEngine/Source/Common/System/BfmeDataChunkParserBinding.cpp).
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

// Retail dispatch array; the following zero separator is outside its extent.
extern void *g_01121B30[2];
extern "C" void __identifier("??_GGen_dtor_0074a730@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?ParseLightingDataChunk@Rva0074A680ParserRegistration@@UAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z")() throw(...);
extern "C" void *__identifier("?g_01121B30@@3PAPAXA")[2] =
{
    (void *)__identifier("??_GGen_dtor_0074a730@@UAEPAXI@Z"), (void *)__identifier("?ParseLightingDataChunk@Rva0074A680ParserRegistration@@UAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z")
};

class Rva0074A680ParserRegistration : public BfmeParserRegistrationVE
{
public:
    Rva0074A680ParserRegistration(DataChunkInput *table,
        AsciiString *labelOverride);
};

Rva0074A680ParserRegistration::Rva0074A680ParserRegistration(
    DataChunkInput *table, AsciiString *labelOverride)
    : BfmeParserRegistrationVE(table,
        (AsciiString *)&AsciiString("GlobalLighting"),
        labelOverride ? labelOverride : &AsciiString::TheEmptyString)
{
    Rva0074A680ParserRegistration *self = this;
    self->m_vftable = g_01121B30;
}
