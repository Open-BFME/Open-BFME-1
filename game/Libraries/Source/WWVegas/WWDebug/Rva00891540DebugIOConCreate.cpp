// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHa /Oy-

// The inline placement operator new/delete in <new> are emitted as COMDATs; they
// must be frameless like every other TU's copy (retail has no address for them),
// so /Oy- is lifted only while the header is compiled.
#pragma optimize("y", on)
#include <new>
#pragma optimize("y", off)

extern void *DebugAllocMemory(unsigned size);

// The constructor is only declared: symbols.csv pins its name to the matched
// ??0DebugIOCon@@QAE@XZ at 0x00891320 (DebugIOConConstructor.cpp; 0x110 bytes
// is sizeof(DebugIOCon) there). The empty body that stood here was a
// non-retail COMDAT copy the link kept. This factory is very likely
// DebugIOCon::Create (Zero Hour debug_io_con.cpp; Debug::PostStaticInit
// registers it as "con"), but its function-pointer DIR32 record keeps the
// address-derived spelling until that record can be retired.
class Rva00891540DebugIOCon
{
public:
    Rva00891540DebugIOCon(void);

private:
    char m_body[0x110];
};

class Rva00891540DebugIOConFactory
{
public:
    static Rva00891540DebugIOCon *Create(void);
};

// ?Create@Rva00891540DebugIOConFactory@@SAPAVRva00891540DebugIOCon@@XZ
Rva00891540DebugIOCon *Rva00891540DebugIOConFactory::Create(void)
{
    return new (DebugAllocMemory(sizeof(Rva00891540DebugIOCon)))
        Rva00891540DebugIOCon();
}
