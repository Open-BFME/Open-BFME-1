// cl: /DNDEBUG /DWIN32 /MD /EHsc /Iinputs/reference/shims/stringinline
// BFME retail RVA 0x00137E80, 284 bytes. The one-argument factory lookup is
// named by matched ScriptActions callers. The test-asset path agrees with
// ThingFactory::findTemplateInternal in the vendored Generals source.
// Previous HorseHordeContain/ObjectCreationUpgrade/SpecialDisguiseUpdate
// destructor claims at this address were raw-byte lifts with wrong identities.
#include "StringInline.h"

// Retail IAT RVA 0x00F594BC is MSVCR71 strncmp (case-sensitive).
extern "C" __declspec(dllimport) int __cdecl strncmp(
    const char *, const char *, unsigned int);

class ThingTemplate
{
public:
    void initForLTA(const AsciiString &);
};

// Read-only views of the already existing factory and its string-key table.
// No objects or vtables are constructed from these partial declarations.
struct Rva001366A0Node
{
    void *next;
    AsciiString key;
    ThingTemplate *value;
};
class Rva00137E80Map
{
public:
    Rva001366A0Node *find(const AsciiString &);
    unsigned int erase(const AsciiString &);
    ThingTemplate *&operator[](const AsciiString &);
};
class BfmeThingFactory
{
public:
    const ThingTemplate *findTemplate(const AsciiString &);
    ThingTemplate *newTemplate(const AsciiString &);
private:
    unsigned char prefix[16];
    Rva00137E80Map map;
};

const ThingTemplate *BfmeThingFactory::findTemplate(const AsciiString &templateName)
{
    Rva001366A0Node *templateNode = map.find(templateName);
    if (templateNode)
        return templateNode->value;

    if (!strncmp(templateName.str(), "***TESTING", 10))
    {
        ThingTemplate *testTemplate = newTemplate(AsciiString("Un-namedTemplate"));
        testTemplate->initForLTA(templateName);
        map.erase(AsciiString("Un-namedTemplate"));
        map[templateName] = testTemplate;
        return findTemplate(templateName);
    }
    return 0;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??ARva00137E80Map@@QAEAAPAVThingTemplate@@ABVAsciiString@@@Z=??A?$hash_map@VAsciiString@@W4Rva001360E0Mapped@@U?$hash@VAsciiString@@@rts@@U?$equal_to@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@W4Rva001360E0Mapped@@@_STL@@@6@@_STL@@QAEAAW4Rva001360E0Mapped@@ABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?erase@Rva00137E80Map@@QAEIABVAsciiString@@@Z=?erase@?$hashtable@U?$pair@$$CBVAsciiString@@PAVThingTemplate@@@_STL@@VAsciiString@@U?$hash@VAsciiString@@@rts@@U?$_Select1st@U?$pair@$$CBVAsciiString@@PAVThingTemplate@@@_STL@@@2@U?$equal_to@VAsciiString@@@2@V?$allocator@U?$pair@$$CBVAsciiString@@PAVThingTemplate@@@_STL@@@2@@_STL@@QAEIABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?newTemplate@BfmeThingFactory@@QAEPAVThingTemplate@@ABVAsciiString@@@Z=?newTemplate@ThingFactory@@QAEPAVThingTemplate@@ABVAsciiString@@@Z")
// Typed callers name this same body as ThingFactory::findTemplate (pin 0x00137E80).
#pragma comment(linker, "/alternatename:?findTemplate@ThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z=?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z")
