// Retail 0x0074A590: full 146-byte NamedCameras registration constructor.
// Three stack arguments; context at +0x0C; base vptr 0x0107C7D0 and derived
// vptr 0x01121B24. No caller names this derived class: retain its address.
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
extern void *g_01121B24[2];
extern "C" void __identifier("??_GGen_dtor_0074a650@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?rva0074D2D0@Rva0074A590ParserRegistration@@UAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z")() throw(...);
extern "C" void *__identifier("?g_01121B24@@3PAPAXA")[2] =
{
    (void *)__identifier("??_GGen_dtor_0074a650@@UAEPAXI@Z"), (void *)__identifier("?rva0074D2D0@Rva0074A590ParserRegistration@@UAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z")
};

class Rva0074A590ParserRegistration : public BfmeParserRegistrationVE
{
public:
    Rva0074A590ParserRegistration(void *context, DataChunkInput *table,
        AsciiString *labelOverride);

private:
    void *m_0c;
};

Rva0074A590ParserRegistration::Rva0074A590ParserRegistration(
    void *context, DataChunkInput *table, AsciiString *labelOverride)
    : BfmeParserRegistrationVE(table,
        (AsciiString *)&AsciiString("NamedCameras"),
        labelOverride ? labelOverride : &AsciiString::TheEmptyString)
{
    Rva0074A590ParserRegistration *self = this;
    self->m_0c = context;
    self->m_vftable = g_01121B24;
}
