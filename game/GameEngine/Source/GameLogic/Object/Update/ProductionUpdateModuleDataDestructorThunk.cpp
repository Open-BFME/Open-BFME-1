// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Nothing defines ??1ProductionUpdateModuleDataBase@@UAE@XZ; its pin 0x0003BD59 is the matched five-byte ILT
// ?j_0003bd59@@YAXXZ, so bind the declaration there instead of giving it a body
// retail keeps elsewhere.
#pragma comment(linker, "/alternatename:??1ProductionUpdateModuleDataBase@@UAE@XZ=?j_0003bd59@@YAXXZ")
// Open-BFME5: clean C++ lift of the ProductionUpdateModuleData destructor.

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *lpAddend);

class BFMERetailAsciiString
{
public:
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();

	char *m_data;
};

class RefCountedThing
{
public:
	virtual ~RefCountedThing();

	void Release_Ref(void)
	{
		if (InterlockedDecrement(&m_refCount) <= 0) {
			delete this;
		}
	}

	long m_refCount;
};

class ThingRef
{
public:
	~ThingRef()
	{
		if (m_ptr) {
			m_ptr->Release_Ref();
		}
	}

private:
	RefCountedThing *m_ptr;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Xfer;

extern "C" const void *__identifier("??_7Snapshot@@6B@")[];

class __declspec(novtable) SnapshotView
{
public:
	virtual ~SnapshotView() { *(const void ***)this = __identifier("??_7Snapshot@@6B@"); }
	virtual void crc(Xfer *) = 0;
	virtual void xfer(Xfer *) = 0;
	virtual void loadPostProcess() = 0;

private:
	unsigned char m_pad[0x18];
};

// Stand-in for the non-inline 12-byte member teardown at retail 0x0003BD59.
class ProductionUpdateModuleDataBase
{
public:
	virtual ~ProductionUpdateModuleDataBase();

private:
	unsigned char m_pad[8];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/ProductionUpdate.h
class ProductionUpdateModuleData : public SnapshotView
{
public:
	virtual ~ProductionUpdateModuleData();

private:
	ProductionUpdateModuleDataBase m_quantityModifiers;
	unsigned char m_gap[0x18];
	BFMERetailAsciiString m_name;
	ThingRef m_ref;
};

// ??1ProductionUpdateModuleData@@UAE@XZ
ProductionUpdateModuleData::~ProductionUpdateModuleData()
{
}


// Nothing defines ??1ProductionUpdateModuleDataBase@@UAE@XZ; its pin 0x0003BD59 is the matched five-byte ILT
// ?j_0003bd59@@YAXXZ, so bind the declaration there instead of giving it a body
// retail keeps elsewhere.
#pragma comment(linker, "/alternatename:??1ProductionUpdateModuleDataBase@@UAE@XZ=?j_0003bd59@@YAXXZ")