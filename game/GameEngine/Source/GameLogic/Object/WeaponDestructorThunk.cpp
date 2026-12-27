// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// One vector member and an inlined base destructor.
//
// The teardown is STLport's size-dispatched deallocate: capacity in bytes from
// +0x48 minus +0x40, rounded by the sar 2 / shl 2 pair to a multiple of four, so
// the element is four bytes and has no destructor -- there is no loop before the
// free.
//
// This class stores its own vptr at entry, so it is not novtable, and the store
// of 0x01073744 at the end is Snapshot's from the base destructor inlined last.
// The mangling is MAE rather than UAE, which makes the destructor protected.
#include <vector>

// Retail vtable 0x010A13F4: ??_G, loadPostProcess, the literal name getter
// 0x001E53B0 (returns "Weapon"), xfer -- BFME's Snapshot order, no crc slot.
#pragma comment(linker, "/alternatename:?GetSnapshotName@Weapon@@MAEPBDXZ=?name@Rva001E53B0Named@@QBEPBDXZ")

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Xfer;

class Snapshot
{
public:
	virtual ~Snapshot() {}
	virtual void loadPostProcess() = 0;
	virtual const char *GetSnapshotName() = 0;
	virtual void xfer(Xfer *) = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class Weapon : public Snapshot
{
protected:
	virtual ~Weapon();
	virtual void loadPostProcess();
	virtual const char *GetSnapshotName();
	virtual void xfer(Xfer *);

private:
	unsigned char m_gap[0x3C];
	std::vector<int> m_entries;
};

// ??1Weapon@@MAE@XZ
Weapon::~Weapon()
{
}
