// cl: /O2 /Ob1 /DNDEBUG /MD
// stlport
// BFME retail 0x001C61C0: STLport vector erase for a 0x5c-byte DamageInfo.

#include <vector>

class DamageInfoInput
{
public:
	DamageInfoInput &operator=(const DamageInfoInput &);

private:
	char m_unreconstructed[0x48];
};

class Snapshot
{
protected:
	virtual void crc();
	virtual void xfer();
	virtual void loadPostProcess();
};

// Match the 0x5C-byte layout used by DamageInfoCopy.cpp.
class DamageInfoOutput : public Snapshot
{
public:
	float m_actualDamageDealt;
	float m_actualDamageClipped;
	bool m_noEffect;
};

class DamageInfo : public Snapshot
{
private:
	DamageInfoInput in;
	DamageInfoOutput out;
};

class BfmeVectorOwner001C61C0 : public _STL::vector<DamageInfo>
{
public:
	DamageInfo *remove(DamageInfo *position);
};

DamageInfo *BfmeVectorOwner001C61C0::remove(DamageInfo *position)
{
	return erase(position);
}
