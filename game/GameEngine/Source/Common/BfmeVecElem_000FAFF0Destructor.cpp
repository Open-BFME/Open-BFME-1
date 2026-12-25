// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
//
// The non-virtual destructor of the 96-byte element walked by the vector
// operations at 0x000FAF90 and 0x000FAFF0. Retail 0x000D1690 destroys the
// 28-byte record at +0x44 through the 0x0002671F ILT (whose 0x000CFA40 body is
// the audited opaque Gen_000F9C60 destructor), then releases the AsciiString
// at +0x00 through StringBase<char>::releaseBuffer at 0x00887940. The member
// layout is the one proven by the matched 96-byte Rva000FB210Element vector
// bodies (Rva000FB2E0Insert.cpp).
//
// The old ??1WorkerAIUpdateModuleData@@UAE@XZ pin at this address is false:
// the real WorkerAIUpdateModuleData destructor is the 79-byte 0x00124510 body
// (AudioEventRTS at +0x90, then its base at +0), matched separately.

class BFMERetailAsciiString
{
public:
	void releaseBuffer();
	void *m_data;
};

// The element's string member destroys through a differently named helper so
// this TU emits no ??1BFMERetailAsciiString COMDAT: retail has exactly one
// selected copy of that thunk (the ledger's 0x0000D828 carve), and every
// emitter here collided with it (census duplicate, 28 units). The inline body
// is unchanged, so the call sites still inline to releaseBuffer 0x00887940.
class BfmeRetString : public BFMERetailAsciiString
{
public:
	BfmeRetString() { }
	~BfmeRetString() { releaseBuffer(); }
};

class Gen_000F9C60
{
public:
	~Gen_000F9C60();
};

class BfmeVecElem_000FAFF0
{
public:
	~BfmeVecElem_000FAFF0();

private:
	BfmeRetString m_name;			// +0x00
	char m_bfmeGap[0x40];				// +0x04
	Gen_000F9C60 m_audioEvent;			// +0x44
};

// ??1BfmeVecElem_000FAFF0@@QAE@XZ
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in UnitRevivalTrackerRevive000FAB10.cpp.
inline __declspec(noinline) BfmeVecElem_000FAFF0::~BfmeVecElem_000FAFF0()
{
}

// ??_GBfmeVecElem_000FAFF0@@QAEPAXI@Z: the scalar deleting destructor MSVC
// emits alongside the non-virtual destructor. Retail 0xD3E80 calls the
// 0xD1690 destructor through the 0x2C3BD ILT, then operator delete 0x881EB0.
void bfmeDeleteBfmeVecElem_000FAFF0(BfmeVecElem_000FAFF0 *block)
{
	delete block;
}

// ?forceBfmeVecElem_000FAFF0DtorBfmeVecElem_000FAFF0@@YAXPAVBfmeVecElem_000FAFF0@@@Z absent-from-retail
void forceBfmeVecElem_000FAFF0DtorBfmeVecElem_000FAFF0(BfmeVecElem_000FAFF0 *object)
{
	object->BfmeVecElem_000FAFF0::~BfmeVecElem_000FAFF0();
}
