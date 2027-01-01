// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
#include "AptObject.h"

class Rva0089CC10Object { public: int get() const; };

class BfmeS1238 { public: BfmeS1238 *bfmeAt1238B(int index); };

int AptObject::slotAt0C()
{
	return ((Rva0089CC10Object *)&m_members)->get() + m_interfaceCount;
}

AptValue *AptObject::slotAt10(int index)
{
	if (index < (int)m_interfaceCount)
		return m_interfaces[index];
	return (AptValue *)((BfmeS1238 *)&m_members)->bfmeAt1238B(index - m_interfaceCount);
}

bool AptObject::slotAt14()
{
	return true;
}

int AptObject::slotAt18()
{
	return (int)&m_members;
}

int AptObject::slotAt1C()
{
	return m_hasClass;
}

void AptObject::slotAt20(int value)
{
	m_hasClass = value != 0;
}

bool AptObject::slotAt24()
{
	return true;
}
