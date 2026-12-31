class BfmeThingLC
{
public:
	int m_bfmeGap[14];							// +0x00
	int m_bfmeC;								// +0x38
	int m_bfmeB;								// +0x3c
	int m_bfmeValue;							// +0x40
	unsigned char m_bfmeGap2[0x69 - 0x44];		// +0x44
	unsigned char m_bfmeD;						// +0x69
	unsigned char m_bfmeE;						// +0x6a
};

extern int g_get_00710fb0;
#define g_bfmeThingLC reinterpret_cast<BfmeThingLC *>(g_get_00710fb0)

class Gen_006E1B80
{
public:
	void bfmeStop(void);
private:
	int m_bfmeGap[7];							// +0x00
	unsigned char m_bfmeFlag;					// +0x1c
	unsigned char m_bfmeGap2[0xa8 - 0x1d];		// +0x1d
	int m_bfmeState;							// +0xa8
};

void Gen_006E1B80::bfmeStop(void)
{
	if (g_bfmeThingLC->m_bfmeValue == 0x42C80000)
	{
		m_bfmeState = 4;

		BfmeThingLC *thing = g_bfmeThingLC;
		thing->m_bfmeValue = 0;
		thing->m_bfmeB = 0;
		thing->m_bfmeC = 0;

		g_bfmeThingLC->m_bfmeD = 0;
		g_bfmeThingLC->m_bfmeE = 0;

		m_bfmeFlag = 0;
	}
}
