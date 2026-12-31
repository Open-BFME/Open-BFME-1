// The former 0x0094AC70 body now has its proven LightEnvironmentClass::Reset
// identity in WW3D2/lightenvironment.cpp.

class BfmeThingHD;

class BfmeOwnerHD
{
public:
	int m_bfmeGap[4];							// +0x00
	BfmeThingHD *m_bfmeThing;					// +0x10
};

class Gen_008C4230
{
public:
	bool bfmeHasThing(void) const;
	__forceinline bool bfmeShown(void) const { return !m_bfmeQuiet; }
	__forceinline BfmeThingHD *bfmeOwnerThing(void) const
	{
		if (m_bfmeKind == 19 && !bfmeShown())
			return 0;

		BfmeOwnerHD *owner = m_bfmeOwner;
		if (owner == 0 || owner == (BfmeOwnerHD *)0xBAADF00D)
			return 0;
		return owner->m_bfmeThing;
	}
private:
	int m_bfmeGap;								// +0x00
	unsigned int m_bfmeKind : 6;				// +0x04 bits 0-5
	unsigned int m_bfmeMid : 9;					//       bits 6-14
	unsigned int m_bfmeQuiet : 1;				//       bit 15
	unsigned int m_bfmeRest : 16;				//       bits 16-31
	int m_bfmeGap2[18];							// +0x08
	BfmeOwnerHD *m_bfmeOwner;					// +0x50
};

// The one kind that hides itself never has an owner worth asking.
bool Gen_008C4230::bfmeHasThing(void) const
{
	return bfmeOwnerThing() != 0;
}
