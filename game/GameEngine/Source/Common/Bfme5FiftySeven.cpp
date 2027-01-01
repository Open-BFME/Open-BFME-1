class BfmeQuadEC
{
public:
	int m_bfmeFirst;					// +0x00
	int m_bfmeSecond;					// +0x04
	int m_bfmeThird;					// +0x08
	int m_bfmeFourth;					// +0x0C
};

class Gen_006D2390
{
public:
	void bfmeGetQuad(BfmeQuadEC *out) const;

private:
	char m_bfmeHead[0x30E8];				// +0x0000
	BfmeQuadEC m_bfmeQuad;					// +0x30E8
};

// ?bfmeGetQuad@Gen_006D2390@@QBEXPAVBfmeQuadEC@@@Z
void Gen_006D2390::bfmeGetQuad(BfmeQuadEC *out) const
{
	*out = m_bfmeQuad;
}

class Gen_0073A2E0
{
public:
	void bfmeSwapBits(void);

private:
	int m_bfmeHead[16];					// +0x00
	unsigned int m_bfmeFirst;				// +0x40
	unsigned int m_bfmeSecond;				// +0x44
	bool m_bfmeDirty;					// +0x48
};

// ?bfmeSwapBits@Gen_0073A2E0@@QAEXXZ
void Gen_0073A2E0::bfmeSwapBits(void)
{
	if (m_bfmeDirty)
	{
		m_bfmeFirst = m_bfmeFirst ^ m_bfmeSecond;
		m_bfmeSecond = m_bfmeSecond ^ m_bfmeFirst;
		m_bfmeFirst = m_bfmeFirst ^ m_bfmeSecond;

		m_bfmeDirty = false;
	}
}

extern bool g_bfmeFlagEC;					// retail 0x012F9DB8

// ?bfmeSet@@YGX_N@Z
void __stdcall bfmeSet(bool value)
{
	if (value)
	{
		g_bfmeFlagEC = true;

		return;
	}

	if (g_bfmeFlagEC)
		g_bfmeFlagEC = false;
}
