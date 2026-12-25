// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5 conversions.

// The +0x0C member is EA's AsciiString (StringBase<char>): retail's destructor
// at 0x001B5550 calls 0x00887940 on it, which is
// ?releaseBuffer@?$StringBase@D@@AAEXXZ, matched in
// game/Libraries/Source/string/StringBase.cpp.  The inline base destructor in
// string_base.h is what makes the call, so the real header types the member.
#include "ascii_string.h"

class BfmeSinkVUH
{
public:
	virtual void bfmeSlot0VUH(int flags);
};

// The base vftable (0x0107FCB0) holds one entry, a scalar deleting destructor,
// so the destructor is virtual.
class BfmeBaseVUH
{
public:
	virtual ~BfmeBaseVUH()
	{
		BfmeSinkVUH *sink = m_bfme04;

		if (sink != 0)
			sink->bfmeSlot0VUH(1);

		m_bfme04 = 0;
	}

	BfmeSinkVUH *m_bfme04;
	char m_bfmePad08[4];
};

// 0x001B5550 is LocomotorTemplate's destructor: the pinned name, the dedicated
// vftable 0x00C9DE9C and the deleting destructor at 0x001B60B0 agree. Only the
// members the destructor touches are declared.
class LocomotorTemplate : public BfmeBaseVUH
{
public:
	virtual ~LocomotorTemplate();
	AsciiString m_bfme0c;
};

LocomotorTemplate::~LocomotorTemplate()
{
}
