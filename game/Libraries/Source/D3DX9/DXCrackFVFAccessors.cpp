// cl: /O1 /MD
// DXCrackFVF field-presence predicates from Summer 2003 D3DX9
// (loadutil.obj, loadx.obj, createmesh.obj).

class DXCrackFVF
{
public:
	bool BNormal();
	bool BDiffuse();
	bool BSpecular();
	bool BTex1();
	int BIndexedWeights();

private:
	unsigned long m_dwFVF;      // +0x00
	unsigned long m_at04;       // +0x04
	unsigned long m_cNormal;    // +0x08
	unsigned long m_at0C;       // +0x0C
	unsigned long m_cDiffuse;   // +0x10
	unsigned long m_cSpecular;  // +0x14
	unsigned long m_cTex1;      // +0x18
	unsigned long m_at1C[7];    // +0x1C..+0x34
	unsigned long m_cWeights;   // +0x38
};

bool DXCrackFVF::BNormal()
{
	return (m_cNormal > 0);
}

bool DXCrackFVF::BDiffuse()
{
	return (m_cDiffuse > 0);
}

bool DXCrackFVF::BSpecular()
{
	return (m_cSpecular > 0);
}

bool DXCrackFVF::BTex1()
{
	return (m_cTex1 > 0);
}

int DXCrackFVF::BIndexedWeights()
{
	return ((m_dwFVF & 0x9000) != 0) && (m_cWeights != 0);
}
