// cl: /EHsc

class Q3EhMember0089C900
{
public:
	~Q3EhMember0089C900();
};

extern "C" void __identifier("?bfmeBump@Gen_008991B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
class Q4Base00D35D68
{
public:
	virtual void v0()
	{
		union { void (*symbol)(); void (Q4Base00D35D68::*member)(); } call;
		call.symbol = &__identifier("?bfmeBump@Gen_008991B0@@QAEXXZ");
		(this->*call.member)();
	}
	virtual void v1()
	{
		union { void (*symbol)(); void (Q4Base00D35D68::*member)(); } call;
		call.symbol = &__identifier("?release@Rva00899560Value@@UAEXXZ");
		(this->*call.member)();
	}
	virtual void v2()
	{
		union { void (*symbol)(); void (Q4Base00D35D68::*member)(); } call;
		call.symbol = &__identifier("?invoke@Rva00891810Object@@QAEXXZ");
		(this->*call.member)();
	}
	virtual void v3() = 0;
	virtual void v4() = 0;
	virtual void v5()
	{
		union { void (*symbol)(); void (Q4Base00D35D68::*member)(); } call;
		call.symbol = &__identifier("?value@Rva00891830False@@QBE_NXZ");
		(this->*call.member)();
	}
	void notify(int a, int b);
	~Q4Base00D35D68() { }
};

extern "C" void __identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ")() throw(...);
extern "C" void __identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z")() throw(...);
extern "C" void __identifier("?value@Rva00899480True@@QBE_NXZ")() throw(...);
class Gen_uwm_00899380 : public Q4Base00D35D68
{
public:
	virtual void v3()
	{
		union { void (*symbol)(); void (Gen_uwm_00899380::*member)(); } call;
		call.symbol = &__identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ");
		(this->*call.member)();
	}
	virtual void v4()
	{
		union { void (*symbol)(); void (Gen_uwm_00899380::*member)(); } call;
		call.symbol = &__identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z");
		(this->*call.member)();
	}
	virtual void v5()
	{
		union { void (*symbol)(); void (Gen_uwm_00899380::*member)(); } call;
		call.symbol = &__identifier("?value@Rva00899480True@@QBE_NXZ");
		(this->*call.member)();
	}
	~Gen_uwm_00899380();

	char m_gap0[8 - 4];
	Q3EhMember0089C900 m_sub;
	char m_gap1[0x18 - 9];
	int m_flag;
};

Gen_uwm_00899380::~Gen_uwm_00899380()
{
	notify(0, 0);
	m_flag = 0;
}
