// cl: /DNDEBUG /MD /EHsc

// RenderObjectDrawModule is reached by the named DefaultParticleModule<5>
// forwarding constructor at 0x005E59C0 and by the concrete module factory at
// 0x005E89C0.  Retail completes the three destructible string members before
// the scalar defaults; keeping that source-level split reproduces its unwind
// state transition while preserving the authentic field layout.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GGen_dtor_005ebc60@@UAEPAXI@Z")() throw(...);

template <typename Character>
class StringBase
{
public:
	StringBase() : m_data(0) {}
	~StringBase();
	void set(const StringBase &other);

private:
	void *m_data;
};

class BfmeR0
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( slot0, BfmeR0, "??_GGen_dtor_005ebc60@@UAEPAXI@Z" )
	virtual ~BfmeR0();
	int m_pad[4];
};

class BfmeR1
{
public:
	virtual void slot1() = 0;
};

class ParticleModule005F2CA0 : public BfmeR0, public BfmeR1
{
public:
	ParticleModule005F2CA0(void *first, void *second);
};

namespace FXParticleSystem
{

class ParticleSystem;

template <typename T>
class TrackingPtr
{
};

class RenderObjectDrawModuleInfo
{
public:
	__forceinline RenderObjectDrawModuleInfo()
		: m_name0(), m_name1(), m_name2()
	{
		m_flag = false;
		m_value00 = 0;
		m_value01 = 0;
		m_value02 = 8;
		m_value10 = 0;
		m_value11 = 0;
		m_value12 = 8;
		m_value20 = 0;
		m_value21 = 0;
		m_value22 = 8;
		m_enabled = false;
		m_type = 0;
	}
	virtual ~RenderObjectDrawModuleInfo();

	unsigned char m_enabled;
	unsigned int m_type;
	unsigned char m_flag;
	::StringBase<char> m_name0;
	unsigned int m_value00;
	unsigned int m_value01;
	unsigned int m_value02;
	::StringBase<char> m_name1;
	unsigned int m_value10;
	unsigned int m_value11;
	unsigned int m_value12;
	::StringBase<char> m_name2;
	unsigned int m_value20;
	unsigned int m_value21;
	unsigned int m_value22;
};
class RenderObjectDrawModule
	: public ::ParticleModule005F2CA0, public RenderObjectDrawModuleInfo
{
public:
	RenderObjectDrawModule(TrackingPtr<ParticleSystem> &system,
		const void *source);
	// Matched out of line (RenderObjectDrawModuleDestructor.cpp).
	virtual ~RenderObjectDrawModule();

	unsigned int m_field58;
};

// ??0RenderObjectDrawModule@FXParticleSystem@@QAE@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@1@PBX@Z
RenderObjectDrawModule::RenderObjectDrawModule(
	TrackingPtr<ParticleSystem> &system, const void *source)
	: ::ParticleModule005F2CA0(&system, const_cast<void *>(source)),
	  RenderObjectDrawModuleInfo()
{
	const unsigned char *bytes = static_cast<const unsigned char *>(source);
	const ::StringBase<char> *name0 =
		reinterpret_cast<const ::StringBase<char> *>(bytes + 0x18);
	const ::StringBase<char> *name1 =
		reinterpret_cast<const ::StringBase<char> *>(bytes + 0x28);
	const ::StringBase<char> *name2 =
		reinterpret_cast<const ::StringBase<char> *>(bytes + 0x38);

	m_flag = bytes[0x14];
	m_name0.set(*name0);
	m_value00 = *reinterpret_cast<const unsigned int *>(bytes + 0x1c);
	m_value01 = *reinterpret_cast<const unsigned int *>(bytes + 0x20);
	m_value02 = *reinterpret_cast<const unsigned int *>(bytes + 0x24);
	m_name1.set(*name1);
	m_value10 = *reinterpret_cast<const unsigned int *>(bytes + 0x2c);
	m_value11 = *reinterpret_cast<const unsigned int *>(bytes + 0x30);
	m_value12 = *reinterpret_cast<const unsigned int *>(bytes + 0x34);
	m_name2.set(*name2);
	m_value20 = *reinterpret_cast<const unsigned int *>(bytes + 0x3c);
	m_value21 = *reinterpret_cast<const unsigned int *>(bytes + 0x40);
	m_value22 = *reinterpret_cast<const unsigned int *>(bytes + 0x44);
	m_enabled = bytes[0x0c];
	m_type = *reinterpret_cast<const unsigned int *>(bytes + 0x10);
	m_field58 = 8;
}

}

// Callers name this body from outside this file differently. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "??0RenderObjectDrawModule@FXParticleSystem@@QAE@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@1@PBX@Z" )();
// ??0RenderObjectDrawModule@FXParticleSystem@@QAE@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@PBX@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??0RenderObjectDrawModule@FXParticleSystem@@QAE@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@PBX@Z" )()
{
	__identifier( "??0RenderObjectDrawModule@FXParticleSystem@@QAE@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@1@PBX@Z" )();
}
