// cl: /DNDEBUG /MD /EHsc
// Retail 0x00410E10, 195 bytes: one of the Drawable::calcPhysicsXform cases.
//
// While the object's AI says so (vtable +0x130), the drawable's roll eases
// toward four times a value from the AI's record (0.8 old, 0.2 new), is limited
// to 0.8 either way and goes to the info's total roll. Open BFME 2 has the same
// method as Drawable::rva00270B0F. The caller, calcPhysicsXform, uses it for
// LOCO_WINGS, but the ILT order contradicts calcPhysicsXformHoverOrWings here.

class Locomotor;

class Rva00410E10AIRecord
{
public:
	unsigned char m_pad000[ 0x474 ];
	float m_474;
};

#define AI_SLOT( n ) virtual void unusedSlot##n();
#define AI_SLOTS8( n ) AI_SLOT( n##0 ) AI_SLOT( n##1 ) AI_SLOT( n##2 ) AI_SLOT( n##3 ) \
	AI_SLOT( n##4 ) AI_SLOT( n##5 ) AI_SLOT( n##6 ) AI_SLOT( n##7 )

class AIUpdateInterface
{
public:
	AI_SLOTS8( 0 ) AI_SLOTS8( 1 ) AI_SLOTS8( 2 ) AI_SLOTS8( 3 ) AI_SLOTS8( 4 )
	AI_SLOTS8( 5 ) AI_SLOTS8( 6 ) AI_SLOTS8( 7 ) AI_SLOTS8( 8 )
	AI_SLOT( 90 ) AI_SLOT( 91 ) AI_SLOT( 92 ) AI_SLOT( 93 )
	virtual bool slot130();					// vtable+0x130
	AI_SLOT( 100 ) AI_SLOT( 101 ) AI_SLOT( 102 ) AI_SLOT( 103 )
	AI_SLOT( 104 ) AI_SLOT( 105 ) AI_SLOT( 106 )
	virtual Rva00410E10AIRecord *slot150();	// vtable+0x150
};

class Object
{
public:
	AIUpdateInterface *getAI() const { return m_ai; }

private:
	unsigned char m_pad000[ 0x204 ];
	AIUpdateInterface *m_ai;				// +0x204
};

class Drawable
{
protected:
	struct PhysicsXformInfo
	{
		float m_totalPitch;
		float m_totalRoll;
		float m_totalYaw;
		float m_totalZ;
	};

	void rva00410E10( const Locomotor *locomotor, PhysicsXformInfo &info );

private:
	unsigned char m_pad000[ 0xfc ];
	Object *m_object;						// +0xfc
	unsigned char m_pad100[ 0x3c ];
	float m_13C;							// +0x13c
};

// The windef.h forms: max is evaluated in both arms of min, as in retail.
#define min( a, b ) ( ( ( a ) < ( b ) ) ? ( a ) : ( b ) )
#define max( a, b ) ( ( ( a ) > ( b ) ) ? ( a ) : ( b ) )

void Drawable::rva00410E10( const Locomotor *locomotor, PhysicsXformInfo &info )
{
	const Object *obj = m_object;
	if (obj == 0)
		return;
	AIUpdateInterface *ai = obj->getAI();
	if (ai == 0 || !ai->slot130())
		return;
	float t = ai->slot150()->m_474 * 4.0f;
	double roll = m_13C * 0.8f + t * 0.2f;
	t = min( 0.8f, max( -0.8f, (float)roll ) );
	m_13C = t;
	info.m_totalRoll = t;
}
