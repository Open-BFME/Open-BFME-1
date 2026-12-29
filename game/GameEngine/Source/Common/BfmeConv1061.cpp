// Open-BFME5 conversions.

class BfmeSubA1061
{
public:
	virtual void bfmeSlot1061S_0(void);
	virtual void bfmeSlot1061S_1(void);
};

class BfmeG1061
{
public:
	virtual void bfmeSlot1061G_0(void);
	virtual void bfmeSlot1061G_1(void);
	virtual void bfmeSlot1061G_2(void);
	virtual void bfmeSlot1061G_3(void);
	virtual void bfmeSlot1061G_4(void);
	virtual void bfmeSlot1061G_5(void);
	virtual void bfmeSlot1061G_6(void);
	virtual void bfmeSlot1061G_7(void);
	virtual void bfmeSlot1061G_8(void);
	virtual void bfmeSlot1061G_9(void);
	virtual void bfmeSlot1061G_10(void);
	virtual void bfmeSlot1061G_11(void);
	virtual void bfmeSlot1061G_12(void);
	virtual void bfmeSlot1061G_13(void);
};

class LANAPI;
extern LANAPI *TheLAN;

extern "C" void __identifier("?_bfme_terminateChildProcesses@GameEngine@@AAEXXZ")() throw(...);
class BfmeT1061
{
public:
	__forceinline void bfmeTail1061(void)
	{
		union { void (*symbol)(); void (BfmeT1061::*member)(void); } call;
		call.symbol = &__identifier("?_bfme_terminateChildProcesses@GameEngine@@AAEXXZ");
		(this->*call.member)();
	}
};

class GameEngine;
extern GameEngine *TheGameEngine;


class BfmeA1061
{
public:
	void bfmeGo1061A(void);
	char m_bfmePad[0x25c];
	BfmeSubA1061 m_bfmeSub;
};

void BfmeA1061::bfmeGo1061A(void)
{
	m_bfmeSub.bfmeSlot1061S_1();
	if (TheLAN)
		reinterpret_cast<BfmeG1061 *>(TheLAN)->bfmeSlot1061G_13();
	(*reinterpret_cast<BfmeT1061 **>(&TheGameEngine))->bfmeTail1061();
}

class ObjectCreationList;
class ObjectCreationListStore
{
public:
	const ObjectCreationList *findObjectCreationList(const char *name) const;
};
extern ObjectCreationListStore *TheObjectCreationListStore;
extern "C" char __identifier("?g_bfmeEmptyAscii@@3QBDB")[];
#define g_bfmeLit1061 __identifier("?g_bfmeEmptyAscii@@3QBDB")

class Rva002DF360
{
public:
	void clear();
};

class BfmeB1061
{
public:
	void bfmeGo1061B(void);
	char m_bfmePad[0x58];
	int m_bfme58;
	char *m_bfme5c;
};

void BfmeB1061::bfmeGo1061B(void)
{
	((Rva002DF360 *)this)->clear();
	char *s;

	if (m_bfme5c)
		s = m_bfme5c + 8;
	else
		s = g_bfmeLit1061;
	m_bfme58 = (int)TheObjectCreationListStore->findObjectCreationList(s);
}

