// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Retail 0x00216690 (139 B): FireWeaponCollide::shouldFireWeapon, the
// protected virtual the class adds (last slot of its primary vtable).
//
// BFME tests the forbidden status first and the required status second, by
// complementing the status copy in place (the BFME2-Rebuild donor's
// FireWeaponCollide.cpp at 2d1a75fbbfef has the same order and in-place
// complement; Zero Hour tests the required status first). The status copy
// stays in ESI/EDI/EBX; each test stores it into one stack temporary and
// calls the out-of-line overlap test. The complement is written in the shape
// of STLport's bitset<86>::flip (word loop, then the high-word mask
// 0x3FFFFF). This unit's unreferenced out-of-line copy of flip() is
// byte-identical to retail 0x00216660 (31 B), which sits between the overlap
// test 0x00216600 and this body.
//
// BFME layout, as the matched FireWeaponCollide constructor and module-data
// factory record it: module data at this+4, object at this+8, m_everFired at
// this+0x18; the module data holds the required status at +0x0C, the
// forbidden status at +0x18 and FireOnce at +0x24; the object status bits
// sit at object+0x90.

// Retail calls ILT 0x000316FB -> 0x00216600, defined in BfmeFlagsZXAny.cpp as
// BfmeFlagsZX::bfmeAnyZX(const BfmeFlagsZX *) const; the test forwards to it.
class BfmeFlagsZX
{
public:
	bool bfmeAnyZX( const BfmeFlagsZX *other ) const;
};

class ObjectStatusMaskType
{
public:
	bool testForAny( const ObjectStatusMaskType &that ) const
	{
		return reinterpret_cast<const BfmeFlagsZX *>( this )->bfmeAnyZX(
			reinterpret_cast<const BfmeFlagsZX *>( &that ) );
	}

	void flip()
	{
		for( unsigned int i = 0; i < 3; ++i )
			m_bits[ i ] = ~m_bits[ i ];
		m_bits[ 2 ] &= 0x003FFFFF;
	}

private:
	unsigned int m_bits[ 3 ];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	const ObjectStatusMaskType &getStatusBits() const
	{
		return m_status;
	}

private:
	unsigned char m_pad[ 0x90 ];
	ObjectStatusMaskType m_status;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/FireWeaponCollide.h
class FireWeaponCollideModuleData
{
private:
	unsigned char m_prefix[ 0x0C ];

public:
	ObjectStatusMaskType m_requiredStatus;
	ObjectStatusMaskType m_forbiddenStatus;
	bool m_fireOnce;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/FireWeaponCollide.h
class FireWeaponCollide
{
protected:
	virtual bool shouldFireWeapon();

	Object *getObject() const
	{
		return m_object;
	}

private:
	const FireWeaponCollideModuleData *getFireWeaponCollideModuleData() const
	{
		return m_moduleData;
	}

	const FireWeaponCollideModuleData *m_moduleData;
	Object *m_object;
	unsigned char m_between[ 0x0C ];
	bool m_everFired;
};

// ?shouldFireWeapon@FireWeaponCollide@@MAE_NXZ
bool FireWeaponCollide::shouldFireWeapon()
{
	const FireWeaponCollideModuleData *d = getFireWeaponCollideModuleData();

	ObjectStatusMaskType status = getObject()->getStatusBits();
	ObjectStatusMaskType tmp = status;

	// any forbidden status fails
	if( tmp.testForAny( d->m_forbiddenStatus ) )
		return false;

	// every required status must be present: no required bit may be clear
	status.flip();
	tmp = status;
	if( tmp.testForAny( d->m_requiredStatus ) )
		return false;

	if( m_everFired && d->m_fireOnce )
		return false;// can only fire once ever

	return true;
}
