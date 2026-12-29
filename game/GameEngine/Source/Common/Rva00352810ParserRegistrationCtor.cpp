// Retail 0x00352810: full 153-byte PlayerScriptsList registration ctor.
// Four arguments and RET16; context/list at +0x0C/+0x10. Base vptr0107C7D0
// becomes derived vptr010E8538 after the string temporary is released.
// Literal VA010E8544 identifies the chunk, not the original class name.
// This is not the no-argument SidesList preparation method of the old dump.
// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringbaseascii/Common /Igame/Libraries/Source/WWVegas/WWLib

#include "AsciiString.h"

// Retail inlines ~AsciiString: temporaries are released by a direct call to
// StringBase<char>::releaseBuffer (0x00887940), not the ??1AsciiString stub.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

class UserParser;
class DataChunkInput;
struct DataChunkInfo;
extern "C" int _bfmeVftVE[];
extern "C" void __identifier("?bfmeAskCW@@YAEPAX0PAVBfmeTargetCW@@@Z")() throw(...);
static __forceinline void bfmeChunkParserVE()
{
    typedef void (__cdecl *Function)();
    reinterpret_cast<Function>(&__identifier("?bfmeAskCW@@YAEPAX0PAVBfmeTargetCW@@@Z"))();
}
extern "C" void __identifier("?ParseScriptListDataChunk@ScriptList@@SA_NAAVDataChunkInput@@PAUDataChunkInfo@@PAX@Z")() throw(...);
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva003528D0Deleting, "?invoke@Rva00191620@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva003528D0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeReadScripts_0035BFB0@Rva00352810ParserRegistration@@QAE_NAAVDataChunkInput@@ABVAsciiString@@@Z")() throw(...);
// Address-derived, as an unrecorded datum must be: no class name is known for
// this two-slot vtable. Retail .rdata VA 0x010E8538 holds ILT 0x0004A6DD
// (0x003528D0) and ILT 0x00035AAD (0x0035BFB0, the parse slot below).
extern "C" void (*const g_Va010E8538[])();
void (*const g_Va010E8538[])() = { __identifier("?destroy@?$Rva003528D0Deleting@$0A@@@QAEPAXI@Z"), __identifier("?bfmeReadScripts_0035BFB0@Rva00352810ParserRegistration@@QAE_NAAVDataChunkInput@@ABVAsciiString@@@Z") };
typedef bool (*BfmeParserCallback)(DataChunkInput &, DataChunkInfo *, void *);

class DataChunkInput
{
public:
    UserParser *registerParser(const AsciiString &name, const AsciiString &label,
        BfmeParserCallback callback, void *userData);
    bool parse(void *userData);
};

class BfmeParserRegistrationVE
{
public:
    // Keep this inline TU copy distinct from the separately owned EA constructor.
    template <typename T>
    __forceinline BfmeParserRegistrationVE(T *table, AsciiString *name,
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

class Rva00352810ParserRegistration : public BfmeParserRegistrationVE
{
public:
    Rva00352810ParserRegistration(void *dataContext, void *localList,
        DataChunkInput *table, AsciiString *labelOverride);

    bool bfmeReadScripts_0035BFB0(DataChunkInput &file, const AsciiString &label);

private:
    void *m_0c;
    void *m_10;
};

Rva00352810ParserRegistration::Rva00352810ParserRegistration(
    void *dataContext, void *localList, DataChunkInput *table,
    AsciiString *labelOverride)
    : BfmeParserRegistrationVE(table,
        (AsciiString *)&AsciiString("PlayerScriptsList"),
        labelOverride ? labelOverride : &AsciiString::TheEmptyString)
{
    Rva00352810ParserRegistration *self = this;
    self->m_0c = dataContext;
    self->m_vftable = (void *)g_Va010E8538;
    self->m_10 = localList;
}

// Retail 0x0035BFB0: the parse slot this derived vtable (0x010E8538 slot 1)
// routes to through the ILT thunk 0x00035AAD, and the only caller of it,
// 0x001916F0, dispatches through that same vtable slot. It registers the
// nested "ScriptList" parser, parses, and hands the collected lists to the
// pair the constructor took: *m_10 is the count and m_0c the list array.
//
// The address is honest about what the body proves and the retail spelling is
// not guessed: the body is thiscall with two arguments and returns bool, so
// it is NOT the static three-argument ScriptList::ParseScriptsDataChunk the
// naked lift carried (that name mangles to RET 12 and a cdecl frame). The
// callback operand 0x00404877 is SafeDisc-stripped in the baseline image
// (0xCC there), so the parser it names is not identified here either.
struct BfmeScriptListReadInfo
{
    int m_numLists;
    void *m_readLists[32];
};

bool Rva00352810ParserRegistration::bfmeReadScripts_0035BFB0(
    DataChunkInput &file, const AsciiString &label)
{
    {
        AsciiString name("ScriptList");
        file.registerParser(name, label, (BfmeParserCallback)__identifier("?ParseScriptListDataChunk@ScriptList@@SA_NAAVDataChunkInput@@PAUDataChunkInfo@@PAX@Z"), 0);
    }

    BfmeScriptListReadInfo readInfo;
    readInfo.m_numLists = 0;

    if (file.parse(&readInfo)) {
        *(int *)m_10 = readInfo.m_numLists;
        for (int i = 0; i < *(int *)m_10; i++)
            ((void **)m_0c)[i] = readInfo.m_readLists[i];
        return true;
    }

    return false;
}

// 0x0001579E (ILT, body 0x001028D0): the chunk-parser callback slot.

// 0x00C7C7D0: the parser binding base vtable.
#pragma comment(linker, "/alternatename:__bfmeVftVE=??_7BfmeParserBindingBaseVE@@6B@")
