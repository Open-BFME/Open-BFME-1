// cl: /DNDEBUG /MD /EHsc
// The AptValue members that retail has out of line.
// Layout and slot evidence: targets/game/reverse/identity_evidence/aptvalue-layout.md.
#include "AptValue.h"
#include "AptValue/AptString.h"

// RVA 0x008991B0, slot 0. The count is masked by hand, not declared as a
// bitfield: a bitfield store comes out as xor-and-xor instead of
// and-shift-or.
void AptValue::AddRef()
{
	unsigned int bits = m_flags;

	unsigned int count = ((bits >> 16) & 0xFFF) + 1;

	if (count > 0xFFF)
		count = 0xFFF;

	m_flags = (bits & 0xF000FFFF) | (count << 16);
}

// RVA 0x008991E0, slot 1. The twelve-bit reference count saturates on
// underflow; a transition to zero queues the value once in the release
// registry, or dispatches slot 2 when the registry is full.
// See targets/game/reverse/identity_evidence/008991e0-inline-root-pool.md.
void AptValue::Release()
{
	unsigned int bits;
	unsigned int index = m_flagsHigh;
	index &= 0xFFF;
	index--;

	unsigned int slot = index;
	if (index > 0xFFF)
		slot = 0xFFF;

	bits = m_flags;
	bits = (bits & 0xF000FFFF) | (slot << 16);
	m_flags = bits;

	if (index != 0)
		return;

	if ((unsigned char)(bits >> 30) & 1)
		return;

	bits |= 0x40000000;
	m_flags = bits;

	if (g_rva01337810GcRoots->m_count < g_rva01337810GcRoots->m_capacity)
		((AptReleaseRegistry *)g_rva01337810GcRoots)->queueIndexed(this);
	else
		slotAt08();
}

// RVA 0x00891810, slot 2.
void AptValue::slotAt08()
{
	slotAt38();
	slotAt3C();
	delete this;
}

// RVA 0x00891830, slot 5.
bool AptValue::slotAt14()
{
	return false;
}

// RVA 0x00891840, slot 6.
int AptValue::slotAt18()
{
	return 0;
}

// RVA 0x00891850, slot 7.
int AptValue::slotAt1C()
{
	return 0;
}

// RVA 0x00891860, slot 8.
void AptValue::slotAt20(int)
{
}

// RVA 0x00891870, slot 9.
bool AptValue::slotAt24()
{
	return false;
}

// RVA 0x00891880, slot 10.
int AptValue::slotAt28(int, int)
{
	return 0;
}

// RVA 0x00891890, slot 11.
bool AptValue::slotAt2C(int, int, int)
{
	return false;
}

// RVA 0x008918A0, slot 12.
void AptValue::slotAt30()
{
	delete this;
}

// RVA 0x008918B0, slot 14.
void AptValue::slotAt38()
{
}

// RVA 0x008918C0, slot 15.
void AptValue::slotAt3C()
{
}

// The conversions. A string object (type 42) keeps its string value at
// +0x20; the class that owns that field is not modelled here.
extern "C" long __cdecl strtol(const char *text, char **end, int base);
extern "C" int __cdecl atoi(const char *text);
extern "C" double __cdecl Rva008921B0Atof(const char *text);
extern unsigned int AptGetSwfVersion();
extern const float g_rva01075350;
extern AptValue *g_bfmeFallbackDB;

struct AptStringObjectView
{
	char m_lead[0x20];
	AptValue *m_value;
};

static __forceinline const AptValue *stringObjectValue(const AptValue *object)
{
	return ((const AptStringObjectView *)object)->m_value;
}

static __forceinline char *aptText(EAStringData *block)
{
	return reinterpret_cast<char *>(block) + 8;
}

// RVA 0x00898300.
int AptValue::toInteger() const
{
	if (isUndefined())
	{
		return 0;
	}

	unsigned int type = m_flags & 0x3F;
	switch (type)
	{
		case 1:
		case 42:
		{
			const AptValue *value = this;
			if (type != 1)
			{
				value = stringObjectValue(this);
			}

			EAStringData *string = ((const AptString *)value)->m_string.data;
			if (string->size > 2 && aptText(string)[0] == '0' && aptText(string)[1] == 'x')
			{
				return strtol(aptText(string), 0, 16);
			}
			return atoi(aptText(string));
		}
		case 5:
			return ((const AptBoolean *)this)->m_value;
		case 7:
			return ((const AptInteger *)this)->m_value;
		case 6:
			return static_cast<int>(((const AptFloat *)this)->m_value);
		default:
			return this != g_bfmeFallbackDB;
	}
}

// RVA 0x008983D0. The true value is the compiler's 1.0f literal.
float AptValue::toNumber()
{
	if (isUndefined())
		return g_rva01075350;

	unsigned int type = m_flags & 0x3f;
	switch (type)
	{
		case 1:
		case 42:
		{
			const AptValue *value = this;
			if (type != 1)
				value = stringObjectValue(this);
			return Rva008921B0Atof(aptText(((const AptString *)value)->m_string.data));
		}
		case 5:
			return ((const AptBoolean *)this)->m_value ? 1.0f : g_rva01075350;
		case 7:
			return static_cast<float>(((const AptInteger *)this)->m_value);
		case 6:
			return ((const AptFloat *)this)->m_value;
		default:
			return (this != g_bfmeFallbackDB) ? 1.0f : g_rva01075350;
	}
}

// RVA 0x00898480: the truth test. The jump table after the final ret is
// compiler data.
bool AptValue::rva00898480Check()
{
	switch (m_flags & 0x3f)
	{
	case 1:
	case 42:
		if (AptGetSwfVersion() == 7)
		{
			const AptValue *value = this;
			if ((m_flags & 0x3f) != 1)
				value = stringObjectValue(this);
			EAStringData *const &string = ((const AptString *)value)->m_string.data;
			return (string != sharedEmptyString012D5298()) ? 1 : 0;
		}
		{
			const AptValue *value = this;
			if ((m_flags & 0x3f) != 1)
				value = stringObjectValue(this);
			EAStringData *string = ((const AptString *)value)->m_string.data;
			if (string->size > 2 && aptText(string)[0] == '0' && aptText(string)[1] == 'x')
			{
				return (strtol(aptText(string), 0, 16) != 0) ? 1 : 0;
			}
			value = this;
			if ((m_flags & 0x3f) != 1)
				value = stringObjectValue(this);
			EAStringData *const &secondString = ((const AptString *)value)->m_string.data;
			return (Rva008921B0Atof(aptText(secondString)) != g_rva01075350) ? 1 : 0;
		}
	case 5:
		return ((const AptBoolean *)this)->m_value;
	case 7:
		return (((const AptInteger *)this)->m_value != 0) ? 1 : 0;
	case 6:
		return (((const AptFloat *)this)->m_value != g_rva01075350) ? 1 : 0;
	default:
		return (this != g_bfmeFallbackDB) ? 1 : 0;
	}
}
