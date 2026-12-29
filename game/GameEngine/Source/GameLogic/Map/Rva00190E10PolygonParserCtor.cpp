// Retail 0x00190E10: full 135-byte polygon-parser constructor.
// Calls the matched 16-byte 0x00190610 parser base with context VA012EF41C;
// adds two fields, installs vptr0109BFBC, and clears the global polygon list.
// The list head/counter/dirty sequence is also matched at 0x0018EE40.
// The exact original derived name is unknown; keep the address-labelled view.
// cl: /DNDEBUG /MD /EHsc
class DataChunkInput;
class AsciiString;
class Rva00190610ParserRegistrationBodyView {};
extern "C" void __identifier( "?invoke@Rva0018F0E0@@QAEXXZ" )() throw( ... );

class Rva00190610ParserRegistration
{
public:
    Rva00190610ParserRegistration(void *, DataChunkInput *, AsciiString *);
    // The matched body this destructor reaches, still filed under another name.
    __forceinline ~Rva00190610ParserRegistration()
    {
        union { void ( *symbol )(); void ( Rva00190610ParserRegistrationBodyView::*member )(); } call;
        call.symbol = &__identifier( "?invoke@Rva0018F0E0@@QAEXXZ" );
        ( ( ( Rva00190610ParserRegistrationBodyView * )( void * )this )->*call.member )();
    }
protected:
    void *m_vptr;
    void *m_table;
    void *m_parser;
    void *m_context;
};

class PolygonTrigger
{
public:
    virtual ~PolygonTrigger();
protected:
    friend class Rva00190E10PolygonParser;
    static int s_currentID;  // retail 0x012ACB4C, defined in PolygonTrigger.cpp
};
struct BfmePolygonTriggerTable { PolygonTrigger *head; };
extern int *g_rva0018EC80;  // retail 0x012ACB50, defined in Rva0018EC80Get.cpp
extern int TheBfmeDrawableDirtyFlags;
class BfmeLinkNode;
extern BfmeLinkNode *g_Rva00EEF41C;
// Retail dispatch cells contain the deleting destructor and parse callback.
extern void *g_0109BFBC[2];
extern "C" void __identifier("??_GGen_dtor_00190ec0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?rva00190f10@Rva00190F10Owner@@QAE_NPAXPAVRva00190F10Arg@@@Z")() throw(...);
extern "C" void *__identifier("?g_0109BFBC@@3PAPAXA")[2] =
{
    (void *)__identifier("??_GGen_dtor_00190ec0@@UAEPAXI@Z"), (void *)__identifier("?rva00190f10@Rva00190F10Owner@@QAE_NPAXPAVRva00190F10Arg@@@Z")
};

class Rva00190E10PolygonParser : public Rva00190610ParserRegistration
{
public:
    Rva00190E10PolygonParser(DataChunkInput *, AsciiString *);
private:
    void *m_10;
    int m_14;
};

Rva00190E10PolygonParser::Rva00190E10PolygonParser(
    DataChunkInput *table, AsciiString *label)
    : Rva00190610ParserRegistration(&g_Rva00EEF41C, table, label)
{
    m_vptr = g_0109BFBC;
    m_10 = &g_Rva00EEF41C;
    m_14 = 0;
    PolygonTrigger *old = ((BfmePolygonTriggerTable*)g_rva0018EC80)->head;
    ((BfmePolygonTriggerTable*)g_rva0018EC80)->head = 0;
    PolygonTrigger::s_currentID = 1;
    delete old;
    TheBfmeDrawableDirtyFlags |= 1;
}
