// Clean reconstruction of the guarded counter transfer at RVA 0x009EB940.

class Rva009EB940Counter
{
public:
	char m_padding[0x28];
	int m_value;
};

class Rva009EB940Receiver
{
public:
	void bump();

	char m_padding[0x10];
	int m_value;
};


class AssetRegistry;
extern "C" AssetRegistry *__identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A");
#define g_theAssetRegistry __identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A")

void Rva009EB940Receiver::bump()
{
	if (g_theAssetRegistry)
	{
		int *counter = &((Rva009EB940Counter *)g_theAssetRegistry)->m_value;
		++*counter;
		m_value = *counter;
	}
}
