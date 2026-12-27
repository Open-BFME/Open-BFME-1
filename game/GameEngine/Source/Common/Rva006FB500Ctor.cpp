// cl: /O2 /Ob0

extern "C" void __identifier("??0GameClient@@QAE@XZ")() throw(...);
class Rva00020004
{
public:
	__forceinline Rva00020004()
	{
		union { void (*symbol)(); void (Rva00020004::*member)(); } call;
		call.symbol = &__identifier("??0GameClient@@QAE@XZ");
		(this->*call.member)();
	}
	virtual void handle();
};

int g_rva006FB500_slot;

class Rva006FB500 : public Rva00020004
{
	int m_04;
	int *m_08;

public:
	Rva006FB500();
};

Rva006FB500::Rva006FB500()
{
	m_08 = &g_rva006FB500_slot;
}
