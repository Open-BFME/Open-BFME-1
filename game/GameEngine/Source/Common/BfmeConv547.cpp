class BfmeRetBWF
{
};


// Matched in game/Libraries/Source/geometry/Geometry.cpp (0x0087E0D0); this view
// forwards to it.
struct Coord3D;
class GeometryInfo
{
public:
	bool rva0087E0D0(const Coord3D *pos, float angle, Coord3D *out);
};

class BfmeCalcBWF
{
public:
	bool bfmeCalcBWF(BfmeRetBWF *one, float value, BfmeRetBWF *two) { return ((GeometryInfo *)this)->rva0087E0D0((const Coord3D *)one, value, (Coord3D *)two); }
};

struct BfmeOwnerBWF
{
	unsigned char m_bfmeHead[0x60];
	BfmeCalcBWF m_bfmeSub;
};

struct BfmeThingBWF
{
	BfmeRetBWF *bfmeGoBWF();
	unsigned char m_bfmeHead[8];
	BfmeRetBWF m_bfmeOne;
	unsigned char m_bfmeGap[0xf];
	BfmeOwnerBWF *m_bfmeOwner;
	float m_bfmeArg;
	unsigned char m_bfmeGap2[0x28];
	BfmeRetBWF m_bfmeTwo;
};

BfmeRetBWF *BfmeThingBWF::bfmeGoBWF()
{
	if (m_bfmeOwner != 0)
	{
		m_bfmeOwner->m_bfmeSub.bfmeCalcBWF(&m_bfmeOne, m_bfmeArg, &m_bfmeTwo);
		return &m_bfmeTwo;
	}
	return &m_bfmeOne;
}
