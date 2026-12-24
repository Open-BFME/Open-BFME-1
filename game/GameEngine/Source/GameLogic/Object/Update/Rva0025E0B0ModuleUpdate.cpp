// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// RVA 0x0025E0B0: finishes the module's GiveUpgradeUpdate-like step, plays the
// module data's effect at the object, sets object status 3 and resets the
// progress value. The module's own class name is unproven.

#define _STLP_NO_EXCEPTIONS 1
#include <bitset>

struct Coord3D;

template <int NUMBITS>
class BitFlags
{
public:
	enum _dummy_kInit { kInit };

	BitFlags(_dummy_kInit, int bitIndex)
	{
		m_bits.set(bitIndex);
	}

private:
	_STL::bitset<NUMBITS> m_bits;
};

typedef BitFlags<86> ObjectStatusMaskType;

class Object;
class Matrix3D;

class FXList
{
public:
	bool bfmeIsBlocked(); // ILT 0x00011F77 -> non-const culling predicate 0x0042DAA0
	void doFXPos(const Coord3D *, const Matrix3D *, float, const Coord3D *) const;
	// ILT 0x0001BB21 -> body 0x004280D0
};

class Object
{
public:
	const Coord3D *getPosition() const { return (const Coord3D *)((const char *)this + 0x38); }
	void setStatus(const ObjectStatusMaskType &status, bool set);
};

// Existing matched address-labelled member at RVA 0x0025DF30.  Its retail
// body consumes ECX immediately; preserve that thiscall receiver through the
// existing ILT 0x00008E90 route.
class Rva0025DF30GiveUpgradeUpdate
{
public:
	void update();
};

struct Rva0025E0B0ModuleData
{
	unsigned char m_unmodelled[0x264];
	FXList *m_fxList;
};

class Rva0025E0B0Module
{
public:
	void update(Object *position);

private:
	const Rva0025E0B0ModuleData *getModuleData() const { return m_moduleData; }

	unsigned char m_unmodelled00[4];
	Rva0025E0B0ModuleData *m_moduleData;
	unsigned char m_unmodelled08[0xe0];
	unsigned char m_flagE8;
	unsigned char m_flagE9;
	unsigned char m_unmodelledEA[2];
	float m_valueEC;
};

void Rva0025E0B0Module::update(Object *position)
{
	if (position == 0)
		return;

	reinterpret_cast<Rva0025DF30GiveUpgradeUpdate *>(this)->update();
	m_flagE9 = 0;

	// Bound by reference: the getter's result is a compiler temporary, and
	// that decides which scratch registers the rest of the body uses.
	const Rva0025E0B0ModuleData *const &data = getModuleData();
	FXList *fxList = data->m_fxList;
	if (fxList != 0 && !fxList->bfmeIsBlocked())
		fxList->doFXPos(position->getPosition(), 0, 0, 0);

	const ObjectStatusMaskType status(ObjectStatusMaskType::kInit, 3);
	position->setStatus(status, true);
	m_flagE8 = 1;
	m_valueEC = 1.0f;
}
