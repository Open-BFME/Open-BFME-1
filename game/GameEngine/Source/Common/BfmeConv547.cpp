#include "../../../Libraries/Include/Lib/Coord3D.h"

class BfmeRetBWF : public Coord3D
{
};

class GeometryInfo
{
public:
	bool rva0087E0D0(const Coord3D *pos, float angle, Coord3D *out);
};

struct BfmeOwnerBWF
{
	unsigned char m_bfmeHead[0x60];
	GeometryInfo m_bfmeSub;
};

struct BfmeThingBWF
{
	BfmeRetBWF *bfmeGoBWF();
	unsigned char m_bfmeHead[8];
	BfmeRetBWF m_bfmeOne;
	unsigned char m_bfmeGap[4];
	BfmeOwnerBWF *m_bfmeOwner;
	float m_bfmeArg;
	unsigned char m_bfmeGap2[0x28];
	BfmeRetBWF m_bfmeTwo;
};

BfmeRetBWF *BfmeThingBWF::bfmeGoBWF()
{
	if (m_bfmeOwner != 0)
	{
		m_bfmeOwner->m_bfmeSub.rva0087E0D0(&m_bfmeOne, m_bfmeArg, &m_bfmeTwo);
		return &m_bfmeTwo;
	}
	return &m_bfmeOne;
}
