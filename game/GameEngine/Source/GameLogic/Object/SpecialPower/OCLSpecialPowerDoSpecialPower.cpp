// cl: /DNDEBUG /MD /EHsc
// ?createInternal@ObjectCreationList@@ABEPAVObject@@PBV2@PBVCoord3D@@1MI@Z is pinned at 0x0003E360 (symbols.csv), which game/GameEngine/Source/GameClient/FXListDoFXPosThunk.cpp already defines as the matched 5-byte body ?doFXPos@FXList@@IBEXPBUCoord3D@@PBVMatrix3D@@M0M@Z (retail 0x001D6770, 62 B); nothing defines this spelling of the name. Bind the call to the body the pin names.
#pragma comment(linker, "/alternatename:?createInternal@ObjectCreationList@@ABEPAVObject@@PBV2@PBVCoord3D@@1MI@Z=?doFXPos@FXList@@IBEXPBUCoord3D@@PBVMatrix3D@@M0M@Z")

//
// OCLSpecialPower::doSpecialPower, retail RVA 0x00262DA0 -- what the
// OCLSpecialPower module does when its power fires.
//
// Identity: OCLSpecialPower's registered constructor 0x002628E0 stores the
// SpecialPowerModuleInterface table 0x010B6010 at +0x10, and this body is that
// table's slot 11 (ILT 0x0000B00A, whose VA appears once in the image), the
// slot Object::doSpecialPower (0x001C3790) calls as doSpecialPower. The shared
// base body 0x0026A550 holds the same slot in every non-overriding power's table.
// Evidence: targets/game/reverse/identity_evidence/specialpower-slot11-12-dospecialpower.md  `this` is
// therefore the SpecialPowerModuleInterface sub-object; -0x08 is the Object and
// -0x10 the OCLSpecialPower module, whose findOCL is already named at
// 0x00262BC0.
//
// It copies the object's own position (Object +0x38), runs the base
// doSpecialPowerAtLocation there, then spawns the module's ObjectCreationList
// at the same spot.

class Coord3D
{
	public:
	int m_x;
	int m_y;
	int m_z;
};

struct ObjectFields
{
	unsigned char m_pad00[ 0x38 ];
	volatile int m_x;
	volatile int m_y;
	volatile int m_z;
	unsigned char m_pad48[ 0x160 ];
	int m_disabledMask;
};

class Object;
class OCLSpecialPower;

// Polymorphic so the derived override below shares its vptr at +0 and the
// direct base call takes `this` unadjusted.
class SpecialPowerModule
{
public:
	virtual void slot00();
	virtual void doSpecialPowerAtLocation( const Coord3D *loc, unsigned int commandOptions );
};

class ObjectCreationList
{
	private:
	friend class OCLSpecialPower;
	Object *createInternal( const Object *primaryObj, const Coord3D *primary,
		const Coord3D *secondary, float angle, unsigned int lifetimeFrames ) const;
};

class OCLSpecialPower : public SpecialPowerModule
{
public:
	virtual void doSpecialPower( unsigned int commandOptions );
	const ObjectCreationList *findOCL() const;
};

void OCLSpecialPower::doSpecialPower( unsigned int commandOptions )
{
	ObjectFields *owner = *(ObjectFields **)( (char *)this - 8 );
	if ( owner->m_disabledMask == 0 )
	{
		volatile Coord3D triple;
		triple.m_x = owner->m_x;
		triple.m_y = owner->m_y;
		triple.m_z = owner->m_z;
		SpecialPowerModule::doSpecialPowerAtLocation( (const Coord3D *)&triple, commandOptions );
		const ObjectCreationList *ocl =
			((const OCLSpecialPower *)( (char *)this - 0x10 ))->findOCL();
		if ( ocl != 0 )
		{
			owner = *(ObjectFields **)( (char *)this - 8 );
			ocl->createInternal( (const Object *)owner,
				(const Coord3D *)&triple, 0, 0.0f, 0 );
		}
	}
}
