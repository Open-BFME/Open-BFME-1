// Retail 0x00450460, full 146-byte MPPositionList registration constructor.
// Same registration/lifetime structure as the matched 0x004502D0 witness;
// this derived view adds only the context at +0x0C, not its extra +0x10 field.
// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringbaseascii/Common /Igame/Libraries/Source/WWVegas/WWLib
// The string xref names MPPositionList. Retail writes 0x0107C7D0 during registration and 0x010F5E84 before return. No caller names the derived class, so the class keeps the retail address.

#include "AsciiString.h"

// Retail inlines ~AsciiString: temporaries are released by a direct call to
// StringBase<char>::releaseBuffer (0x00887940), not the ??1AsciiString stub.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

class UserParser;
class DataChunkInput;
struct DataChunkInfo;
extern "C" int _bfmeVftVE[];
extern "C" int g_Va010F5E84[];
extern "C" void __identifier("?bfmeAskCW@@YAEPAX0PAVBfmeTargetCW@@@Z")() throw(...);
static __forceinline void bfmeChunkParserVE()
{
    typedef void (__cdecl *Function)();
    reinterpret_cast<Function>(&__identifier("?bfmeAskCW@@YAEPAX0PAVBfmeTargetCW@@@Z"))();
}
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

class Rva00450460ParserRegistration : public BfmeParserRegistrationVE
{
public:
    Rva00450460ParserRegistration(void *extra, DataChunkInput *table,
        AsciiString *labelOverride);

private:
    void *m_0c;
};

Rva00450460ParserRegistration::Rva00450460ParserRegistration(
    void *extra, DataChunkInput *table, AsciiString *labelOverride)
    : BfmeParserRegistrationVE(table,
        (AsciiString *)&AsciiString("MPPositionList"),
        labelOverride ? labelOverride : &AsciiString::TheEmptyString)
{
    Rva00450460ParserRegistration *self = this;
    self->m_0c = extra;
    self->m_vftable = g_Va010F5E84;
}
