// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Nothing defines ??1TransportContainModuleDataBase@@UAE@XZ; its pin 0x000376E1 is the matched five-byte ILT
// ?j_000376e1@@YAXXZ, so bind the declaration there instead of giving it a body
// retail keeps elsewhere.
#pragma comment(linker, "/alternatename:??1TransportContainModuleDataBase@@UAE@XZ=?j_000376e1@@YAXXZ")
// Open-BFME5: TransportContainModuleData dtor. SEH BFMERetailAsciiString @+0x174 then base.

// Retail destroys this member with a direct call to
// StringBase<char>::releaseBuffer (0x00887940) -- the member is a retail
// AsciiString, not the WWLib Buffer whose own destructor is the 40-byte
// body at 0x009E1E30, so name it the way the other lifted ModuleData
// destructors already do.
class BFMERetailAsciiString
{
public:
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();
	unsigned char m_pad[4];
};

class TransportContainModuleDataBase
{
public:
	virtual ~TransportContainModuleDataBase();
private:
	unsigned char m_pad[0x170];
};

class __declspec(novtable) TransportContainModuleData : public TransportContainModuleDataBase
{
public:
	virtual ~TransportContainModuleData();
private:
	BFMERetailAsciiString m_buffer;
};

// ??1TransportContainModuleData@@UAE@XZ
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in HelixContain.cpp,
// RiderChangeContain.cpp.
inline __declspec(noinline) TransportContainModuleData::~TransportContainModuleData()
{
}


// Nothing defines ??1TransportContainModuleDataBase@@UAE@XZ; its pin 0x000376E1 is the matched five-byte ILT
// ?j_000376e1@@YAXXZ, so bind the declaration there instead of giving it a body
// retail keeps elsewhere.
#pragma comment(linker, "/alternatename:??1TransportContainModuleDataBase@@UAE@XZ=?j_000376e1@@YAXXZ")

// ?forceTransportContainModuleDataDtorTransportContainModuleData@@YAXPAVTransportContainModuleData@@@Z absent-from-retail
void forceTransportContainModuleDataDtorTransportContainModuleData(TransportContainModuleData *object)
{
	object->TransportContainModuleData::~TransportContainModuleData();
}
