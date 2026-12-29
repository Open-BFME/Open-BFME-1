// cl: /DNDEBUG /MD /EHsc

class Gen00529110Owner
{
public:
	virtual void slot00(void) = 0;
	virtual void slot01(void) = 0;
	virtual void slot02(void) = 0;
	virtual void slot03(void) = 0;
	virtual void slot04(void) = 0;
	virtual void slot05(void) = 0;
	virtual void slot06(void) = 0;
	virtual void slot07(void) = 0;
	virtual void slot08(void) = 0;
	virtual void slot09(void) = 0;
	virtual void slot10(void) = 0;
	virtual void slot11(void) = 0;
	virtual bool bfmeShouldRestore(void) = 0;
	virtual void slot13(void) = 0;
	virtual void bfmeSetVisible(bool visible) = 0;
	virtual void bfmeRestore(void) = 0;
};

class AptMapPreview
{
public:
	~AptMapPreview();
private:
	unsigned char m_data[0x40];
};

class Gen00529110ElementBodyView {};
extern "C" void __identifier( "?m@Gen_004b5a70@@QAEXXZ" )() throw( ... );

class Gen00529110Element
{
public:
	__declspec( noinline ) ~Gen00529110Element()
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); void ( Gen00529110ElementBodyView::*member )(); } call;
		call.symbol = &__identifier( "?m@Gen_004b5a70@@QAEXXZ" );
		( ( ( Gen00529110ElementBodyView * )( void * )this )->*call.member )();
	}
private:
	int m_data;
};

class Gen00252DA0
{
public:
	~Gen00252DA0();
	int m_data[6];
	bool m_flag;
	unsigned char m_padding[3];
};

class SkirmishScreenState
{
public:
	virtual void slot0(void);
	virtual void slot1(void);
	virtual void slot2(void);
	~SkirmishScreenState();

private:
	Gen00529110Owner *m_owner;
	void *m_firstGame;
	void *m_secondGame;
	bool m_flag10;
	bool m_flag11;
	bool m_flag12;
	bool m_flag13;
	bool m_flag14;
	bool m_flag15;
	bool m_flag16;
	bool m_flag17;
	bool m_visible;
	unsigned char m_unmodelled19[3];
	int m_value1C;
	int m_value20;
	int m_value24;
	AptMapPreview m_member28;
	void *m_first[8];
	Gen00529110Element m_elements[8];
	void *m_second[8];
	void *m_third[8];
	void *m_fourth[8];
	void *m_required;
	Gen00252DA0 m_member10C;
	void *m_field128;
};

extern SkirmishScreenState *TheSkirmishScreenState;

// Tear down the UI controller after restoring its owner's presentation state.
// ??1SkirmishScreenState@@QAE@XZ
SkirmishScreenState::~SkirmishScreenState()
{
	if (m_visible)
	{
		m_visible = false;
		m_owner->bfmeSetVisible(false);
		if (m_owner->bfmeShouldRestore())
			m_owner->bfmeRestore();
	}
	if (TheSkirmishScreenState == this)
		TheSkirmishScreenState = 0;
}

void forceSkirmishScreenStateDelete(SkirmishScreenState *state)
{
	delete state;
}
