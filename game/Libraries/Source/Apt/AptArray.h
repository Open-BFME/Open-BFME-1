#ifndef APT_ARRAY_H
#define APT_ARRAY_H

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

#endif
