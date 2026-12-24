// cl: /O2 /MT
// AptArray::sMethod_shift (0x008B9080): the script method that takes the first
// element off an array and moves the others down one place. An array without
// elements, or a value that is no array, gives the undefined value.
//
// The name and the shape come from the matched BFME 2 function of the same name
// (AptArrayConstructor.cpp); the member layout is the one that the matched pop
// at 0x008B9020 uses.
#include <string.h>

class AptValue;
extern AptValue *g_bfmeFallbackDB;

class AptArray
{
public:
	static AptValue *sMethod_shift(AptValue *pThis, int nParams);

	AptValue *At(int i) { return (AptValue *)((unsigned int)mpValues[i] & ~1u); }
	AptValue *get(int i)
	{
		if (i >= 0 && i < mnLength)
		{
			AptValue *aptValue = At(i);
			if (!aptValue)
				aptValue = g_bfmeFallbackDB;
			return aptValue;
		}
		return g_bfmeFallbackDB;
	}

private:
	unsigned char m_pad00[0x20];
	AptValue **mpValues;
	int mnCapacity;
	int mnLength;
};

class AptValue
{
public:
	bool isUndefined() const
	{
		unsigned char bit = (unsigned char)(m_flags >> 15);
		bit = ~bit;
		return (bit & 1) != 0;
	}
	bool isArray() const { return (m_flags & 0x3f) == 0x16 && !isUndefined(); }
	AptArray *c_array() { return (AptArray *)this; }

private:
	unsigned char m_pad00[4];
	unsigned int m_flags;
};

AptValue *AptArray::sMethod_shift(AptValue *pThis, int nParams)
{
	AptValue *result = g_bfmeFallbackDB;
	if (pThis->isArray())
	{
		AptArray *array = pThis->c_array();
		if (array->mnLength > 0)
		{
			result = array->get(0);
			--array->mnLength;
			if (array->mnLength)
				memmove(&array->mpValues[0], &array->mpValues[1], sizeof(AptValue *) * array->mnLength);
			array->mpValues[array->mnLength] = 0;
		}
	}
	return result;
}
