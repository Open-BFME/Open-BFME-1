// cl: /DNDEBUG /DWIN32 /MD /EHs-c- /D_STLP_USE_STATIC_LIB
// stlport
//
// Retail 0x002DEFE0, 229 bytes: the one-argument worker behind
// Rva002DF100::test (0x002DF100).  It takes the object ID at +0x08 of its
// argument and tests the object's 192 bits at +0x224, joined with its
// controlling player's bits at +0x8C, against the required and forbidden
// masks at +0x04 and +0x1C.  Without an argument the answer is no; without an
// object it is yes only when nothing is required.  Open-BFME-2 has the 128-bit
// form of this body at 0x00507558.  The class and member names are not
// recorded and stay as the caller's pin has them.
//
// testSetAndClear is defined here, as in its own unit
// BitFlags192TestSetAndClear.cpp: with only a declaration the compiler treats
// the joined mask as escaped and keeps it in memory across the call.
#include <bitset>

#include "../../Include/Common/ScalarTypes.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/BitFlags.h
template <size_t NUMBITS>
class BitFlags
{
public:
	__declspec(noinline) Bool testSetAndClear(const BitFlags& mustBeSet, const BitFlags& mustBeClear) const;
	Bool any() const { return m_bits.any(); }
	void set(const BitFlags& other) { m_bits |= other.m_bits; }

private:
	_STL::bitset<NUMBITS> m_bits;
};

template <size_t NUMBITS>
Bool BitFlags<NUMBITS>::testSetAndClear(const BitFlags& mustBeSet, const BitFlags& mustBeClear) const
{
	BitFlags tmp = *this;
	tmp.m_bits &= mustBeClear.m_bits;
	if (tmp.m_bits.any())
		return false;

	tmp = *this;
	tmp.m_bits.flip();
	tmp.m_bits &= mustBeSet.m_bits;
	if (tmp.m_bits.any())
		return false;

	return true;
}

#include "../../Include/Common/ObjectID.h"

class Player
{
public:
	const BitFlags<192>& getMask8C() const { return m_mask8C; }
private:
	unsigned char m_unmodelled00[0x8C];
	BitFlags<192> m_mask8C;					// +0x8C
};

class Object
{
public:
	Player *getControllingPlayer() const;
	const BitFlags<192>& getMask224() const { return m_mask224; }
private:
	unsigned char m_unmodelled000[0x224];
	BitFlags<192> m_mask224;				// +0x224
};

class GameLogic
{
public:
	Object *findObjectByID(ObjectID id);
};
extern GameLogic *TheGameLogic;

struct Rva002DEFE0Argument
{
	unsigned char m_unmodelled00[0x08];
	ObjectID m_objectID;					// +0x08
};

class Rva002DF100
{
public:
	unsigned char testOne(void *argument);

private:
	unsigned int m_unmodelled00;
	BitFlags<192> m_required04;				// +0x04
	BitFlags<192> m_forbidden1C;			// +0x1C
};

unsigned char Rva002DF100::testOne(void *argument)
{
	if (!argument)
		return false;

	Object *object = TheGameLogic->findObjectByID(((Rva002DEFE0Argument *)argument)->m_objectID);
	if (!object)
	{
		if (m_required04.any())
			return false;
		return true;
	}

	BitFlags<192> mask = object->getMask224();
	Player *player = object->getControllingPlayer();
	mask.set(player->getMask8C());
	if (mask.testSetAndClear(m_required04, m_forbidden1C))
		return true;
	return false;
}
