// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: LifeEventModuleInfo copy constructor.

#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

namespace FXParticleSystem
{

class LifeEventModuleInfoBase
{
public:
	LifeEventModuleInfoBase(const LifeEventModuleInfoBase &) {}
	virtual ~LifeEventModuleInfoBase() {}
};

struct LifeEventValueBlock
{
	unsigned int m_a;
	unsigned int m_b;
	unsigned int m_c;
};

class LifeEventModuleInfo : public LifeEventModuleInfoBase
{
public:
	LifeEventModuleInfo(const LifeEventModuleInfo &);
	virtual ~LifeEventModuleInfo();

private:
	AsciiString m_name;
	LifeEventValueBlock m_values;
	unsigned int m_eventType;
};

// ??0LifeEventModuleInfo@FXParticleSystem@@QAE@ABV01@@Z
LifeEventModuleInfo::LifeEventModuleInfo(const LifeEventModuleInfo &that)
	: LifeEventModuleInfoBase(that),
	  m_name(that.m_name),
	  m_values(that.m_values),
	  m_eventType(that.m_eventType)
{
}

}
