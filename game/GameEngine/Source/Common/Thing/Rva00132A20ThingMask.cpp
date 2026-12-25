// ?rva00132a20@Rva00132A20ThingMask@@QBE_NABV1@@Z
// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x00132A20 intersects six 32-bit words from the object and the
// const reference argument, then scans those six result words.  Its lexical
// class and member names are not recovered; this address-derived identity
// preserves that uncertainty while retaining the real thiscall body.

class Rva00132A20ThingMask
{
	unsigned int m_words[6];

public:
	bool any() const;
	bool rva00132a20(const Rva00132A20ThingMask &) const;
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in Rva0039F0A0FilterAccepts.cpp.
inline bool Rva00132A20ThingMask::any() const
{
	for (unsigned int i = 0; i < 6; ++i)
	{
		if (m_words[i] != 0)
			return true;
	}
	return false;
}

bool Rva00132A20ThingMask::rva00132a20(
	const Rva00132A20ThingMask &that) const
{
	Rva00132A20ThingMask tmp = that;
	for (unsigned int i = 0; i < 6; ++i)
		tmp.m_words[i] &= m_words[i];
	return tmp.any();
}

// ?forceRva00132A20ThingMaskAny@@YAPAXXZ absent-from-retail
void *forceRva00132A20ThingMaskAny()
{
	bool (Rva00132A20ThingMask::*function)() const = &Rva00132A20ThingMask::any;
	return *(void **)&function;
}
