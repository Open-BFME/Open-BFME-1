// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
#include "AptObject.h"

class Rva0089CC10Object { public: int get() const; };

class BfmeS1238 { public: BfmeS1238 *bfmeAt1238B(int index); };

extern "C" int __cdecl strcmp(const char *a, const char *b);

// Set by the builtin registration (RVA 0x0089ABC0).
int g_bfmeRegisterClass1015 = 0;

class Gen0089C880 { public: void handle(); };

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

// The name argument is a string whose characters start eight bytes into
// its block.
int AptObject::slotAt28(int self, int name)
{
	return strcmp(*(const char **)name + 8, "registerClass") == 0 ? g_bfmeRegisterClass1015 : 0;
}

void AptObject::slotAt3C()
{
	((Gen0089C880 *)&m_members)->handle();
	slotAt40(0, 0);
}
