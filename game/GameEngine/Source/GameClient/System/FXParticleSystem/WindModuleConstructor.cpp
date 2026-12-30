// Wind-family constructor at RVA 0x005FEAD0, complete 271 bytes.
// The DefaultModuleTag<7> factory and the retail source-path/name literals
// establish the family; the concrete historical class name is unresolved.
// The retail primary address point is [deleting dtor, update, purecall,
// refresh].  The +0x14 and +0x18 address points each contain one pure
// virtual entry; the +0x1c WindInfo address point is [dtor, no-op, name,
// refresh].  The constructor body and float/RNG semantics are frozen from
// the exact shape3 source.
// cl: /DNDEBUG /MD /EHsc /O2 /Ob2

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeRefresh@Gen_005fe880@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005E30B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E30C0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@Rva005FE480Owner@@QAEXXZ")() throw(...);

extern float GetGameClientRandomValueReal(float low, float high,
	char *file, int line);

namespace FXParticleSystem
{

class ParticleSystem;
class BfmeFlagTarget;
template <class T> class TrackingPtr { };

class Rva005FEA50PrimaryBase
{
public:
	virtual ~Rva005FEA50PrimaryBase();
	virtual void update();
	virtual void unknown() = 0;
	virtual void refresh();
private:
	unsigned int m_padding[4];
};

class Rva005FEA50SecondBase
{
public:
	virtual void unknown() = 0;
};

class Rva005FEA50ThirdBase
{
public:
	virtual void unknown() = 0;
};

class Rva005FEA50WindInfoBase
{
public:
	BFME_TABLE_BASE
	virtual ~Rva005FEA50WindInfoBase();
	BFME_TABLE_SLOT( noOp, Rva005FEA50WindInfoBase, "?Rva005E30B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( name, Rva005FEA50WindInfoBase, "?name@Rva005E30C0Named@@QBEPBDXZ" )
	virtual void refresh();
};

}

class Thing;
class ModuleData;

// The matched constructor 0x005FEA50, under its own name; the empty layer below
// only forwards to it.
class TransitionDamageFXShape005FEA50
	: public FXParticleSystem::Rva005FEA50PrimaryBase,
	  public FXParticleSystem::Rva005FEA50SecondBase,
	  public FXParticleSystem::Rva005FEA50ThirdBase,
	  public FXParticleSystem::Rva005FEA50WindInfoBase
{
public:
	TransitionDamageFXShape005FEA50(Thing *system, const ModuleData *source);
	virtual ~TransitionDamageFXShape005FEA50();
};

namespace FXParticleSystem
{

class __declspec(novtable) Rva005FEA50Base : public TransitionDamageFXShape005FEA50
{
public:
	Rva005FEA50Base(Thing *system, const ModuleData *source)
		: TransitionDamageFXShape005FEA50(system, source)
	{
	}
	virtual ~Rva005FEA50Base();
};

class DefaultModuleTemplate7 { };

class Rva005FEAD0DefaultModule7 : public Rva005FEA50Base
{
public:
	BFME_TABLE_BASE
	Rva005FEAD0DefaultModule7(TrackingPtr<ParticleSystem> &system,
		const DefaultModuleTemplate7 *source);
	BFME_TABLE_SLOT( update, Rva005FEAD0DefaultModule7, "?update@Rva005FE480Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( refresh, Rva005FEAD0DefaultModule7, "?bfmeRefresh@Gen_005fe880@@QAEXPAVBfmeFlagTarget@@@Z" )
private:
	unsigned int m_value20;
	unsigned int m_value24;
	unsigned int m_value28;
	unsigned int m_value2c;
	float m_windAngle;
	unsigned int m_windAngleChange;
	unsigned int m_windAngleChangeMin;
	unsigned int m_windAngleChangeMax;
	float m_windMotionStartAngle;
	float m_windMotionStartAngleMin;
	float m_windMotionStartAngleMax;
	float m_windMotionEndAngle;
	float m_windMotionEndAngleMin;
	float m_windMotionEndAngleMax;
	unsigned char m_windMotionMovingToEndAngle;
	unsigned char m_padding59[3];
	unsigned int m_value5c;
	unsigned int m_value60;
};

Rva005FEAD0DefaultModule7::Rva005FEAD0DefaultModule7(
	TrackingPtr<ParticleSystem> &system,
	const DefaultModuleTemplate7 *source)
	: Rva005FEA50Base((Thing *)&system, (const ModuleData *)source)
{
	const unsigned char *sourceBytes = (const unsigned char *)source;
	const char *file =
		"F:\\bfme\\Code\\gameengine\\Source\\GameClient\\System\\FXParticleSystem\\fxpswindmodule.cpp";
	m_value20 = *(const unsigned int *)(sourceBytes + 0x0c);
	m_value24 = *(const unsigned int *)(sourceBytes + 0x10);
	m_value28 = *(const unsigned int *)(sourceBytes + 0x14);
	m_value2c = *(const unsigned int *)(sourceBytes + 0x18);
	m_windAngleChange = *(const unsigned int *)(sourceBytes + 0x20);
	m_windAngleChangeMin = *(const unsigned int *)(sourceBytes + 0x24);
	m_windAngleChangeMax = *(const unsigned int *)(sourceBytes + 0x28);
	m_windMotionStartAngleMin = *(const float *)(sourceBytes + 0x30);
	m_windMotionStartAngleMax = *(const float *)(sourceBytes + 0x34);
	m_windMotionEndAngleMin = *(const float *)(sourceBytes + 0x3c);
	m_windMotionEndAngleMax = *(const float *)(sourceBytes + 0x40);
	m_windMotionMovingToEndAngle = *(sourceBytes + 0x44);
	m_windMotionStartAngle = GetGameClientRandomValueReal(
		m_windMotionStartAngleMin, m_windMotionStartAngleMax, (char *)file, 0xe1);
	m_windMotionEndAngle = GetGameClientRandomValueReal(
		m_windMotionEndAngleMin, m_windMotionEndAngleMax, (char *)file, 0xe2);
	m_windAngle = GetGameClientRandomValueReal(
		m_windMotionStartAngle, m_windMotionEndAngle, (char *)file, 0xe3);
	m_value5c = *(const unsigned int *)(sourceBytes + 0x48);
	m_value60 = *(const unsigned int *)(sourceBytes + 0x4c);
}

}
