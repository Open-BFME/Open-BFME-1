// cl: /GX

// Insertion sort and snapshot helpers.
//
// 0x00340860, 0x00452910, 0x00452970 and 0x00753460 are the unguarded linear
// insert of an insertion sort. The comparator arrives BY VALUE as the third
// argument -- lea ecx,[esp+0x20] takes the address of that argument slot, it
// is not a local -- and it is called with the pending value first and the
// element second. The loop is rotated: the element for the next comparison is
// loaded before the call, and the walk runs backwards four bytes at a time.
//
// 0x009F2880 fills a two-byte pair with
// true and hands its address to virtual slot ten of the argument, then passes the
// argument on to the member at +0x04. Both bytes come from one mov al,1, and
// the pair lives in the four bytes reserved by the push ecx in the prologue.

struct BfmeFlagPair
{
	bool m_bfmeFirst;
	bool m_bfmeSecond;
};

struct BfmeInsertCompareA
{
	bool operator()(void *pending, void *element);		// ILT 0x00024B81
};

class BfmeInsertCompareBBodyView {};
extern "C" void __identifier( "??RQ4Sort004566F0@@QBE_NHH@Z" )() throw( ... );

struct BfmeInsertCompareB
{
	__declspec( noinline ) bool operator()( void * pending, void * element )
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); bool ( BfmeInsertCompareBBodyView::*member )( void *, void * ); } call;
		call.symbol = &__identifier( "??RQ4Sort004566F0@@QBE_NHH@Z" );
		return ( ( ( BfmeInsertCompareBBodyView * )( void * )this )->*call.member )( pending, element );
	}		// ILT 0x00024055
};

class BfmeInsertCompareCBodyView {};
extern "C" void __identifier( "??RS4Cmp00452A50@@QBE_NHH@Z" )() throw( ... );

struct BfmeInsertCompareC
{
	__declspec( noinline ) bool operator()( void * pending, void * element )
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); bool ( BfmeInsertCompareCBodyView::*member )( void *, void * ); } call;
		call.symbol = &__identifier( "??RS4Cmp00452A50@@QBE_NHH@Z" );
		return ( ( ( BfmeInsertCompareCBodyView * )( void * )this )->*call.member )( pending, element );
	}		// ILT 0x00039CB1
};

class BfmeInsertCompareDBodyView {};
extern "C" void __identifier( "??RQ4Sort00755050@@QBE_NHH@Z" )() throw( ... );

struct BfmeInsertCompareD
{
	__declspec( noinline ) bool operator()( void * pending, void * element )
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); bool ( BfmeInsertCompareDBodyView::*member )( void *, void * ); } call;
		call.symbol = &__identifier( "??RQ4Sort00755050@@QBE_NHH@Z" );
		return ( ( ( BfmeInsertCompareDBodyView * )( void * )this )->*call.member )( pending, element );
	}		// ILT 0x0002952D
};

// ?bfmeLinearInsert_00340860@@YAXPAPAXPAXUBfmeInsertCompareA@@@Z
void bfmeLinearInsert_00340860(void **last, void *pending, BfmeInsertCompareA compare)
{
	void **previous = last - 1;

	while (compare(pending, *previous))
	{
		*last = *previous;
		last = previous;
		--previous;
	}

	*last = pending;
}

// ?bfmeLinearInsert_00452910@@YAXPAPAXPAXUBfmeInsertCompareB@@@Z
void bfmeLinearInsert_00452910(void **last, void *pending, BfmeInsertCompareB compare)
{
	void **previous = last - 1;

	while (compare(pending, *previous))
	{
		*last = *previous;
		last = previous;
		--previous;
	}

	*last = pending;
}

// ?bfmeLinearInsert_00452970@@YAXPAPAXPAXUBfmeInsertCompareC@@@Z
void bfmeLinearInsert_00452970(void **last, void *pending, BfmeInsertCompareC compare)
{
	void **previous = last - 1;

	while (compare(pending, *previous))
	{
		*last = *previous;
		last = previous;
		--previous;
	}

	*last = pending;
}

// ?bfmeLinearInsert_00753460@@YAXPAPAXPAXUBfmeInsertCompareD@@@Z
void bfmeLinearInsert_00753460(void **last, void *pending, BfmeInsertCompareD compare)
{
	void **previous = last - 1;

	while (compare(pending, *previous))
	{
		*last = *previous;
		last = previous;
		--previous;
	}

	*last = pending;
}

class BfmeFlagTarget
{
public:
	virtual void bfmeSlot0(void);
	virtual bool bfmeSlot1(void);
	virtual void bfmeSlot2(void);
	virtual bool bfmeSlot3(void);
	virtual bool bfmeSlot4(void);
	virtual void bfmeSlot5(void);
	virtual void bfmeSlot6(void);
	virtual void bfmeSlot7(void);
	virtual void bfmeSlot8(void);
	virtual void bfmeSlot9(void);
	virtual void bfmeDescribe(BfmeFlagPair *flags);		// slot 10, vtable+0x28
	virtual void bfmeSlot11(void);
	virtual void bfmeSlot12(void);
	virtual void bfmeSlot13(void);
	virtual void bfmeSlot14(void);
	virtual void bfmeSlot15(void);
	virtual void bfmeSlot16(void);
	virtual void bfmeSlot17(void);
	virtual void bfmeSlot18(void);
	virtual void bfmeSlot19(void);
	virtual void bfmeSlot20(void);
	virtual void bfmeSlot21(void);
	virtual void bfmeSlot22(void *region);			// slot 22, vtable+0x58
	virtual void bfmeSlot23(void);
	virtual void bfmeSlot24(void);
	virtual void bfmeSlot25(void);
	virtual void bfmeSlot26(void);
	virtual void bfmeSlot27(float *value);			// slot 27, vtable+0x6C
	virtual void bfmeSlot28(void);
	virtual void bfmeSlot29(unsigned int *value);		// slot 29, vtable+0x74
	virtual void bfmeSlot30(int *value);			// slot 30, vtable+0x78
	virtual void bfmeSlot31(void);
	virtual void bfmeSlot32(void);
	virtual void bfmeSlot33(void);
	virtual void bfmeSlot34(void);
	virtual void bfmeSlot35(bool *value);			// slot 35, vtable+0x8C
};

class BfmeSinkD
{
public:
	void bfmeAccept(BfmeFlagTarget *target);		// retail 0x009F49F0
};

class Gen_009F2880
{
public:
	void bfmeDescribe(BfmeFlagTarget *target);

private:
	char m_bfmeHead[4];
	BfmeSinkD *m_bfmeSink;					// +0x04
};

// ?bfmeDescribe@Gen_009F2880@@QAEXPAVBfmeFlagTarget@@@Z
void Gen_009F2880::bfmeDescribe(BfmeFlagTarget *target)
{
	BfmeFlagPair flags;

	flags.m_bfmeFirst = true;
	flags.m_bfmeSecond = true;

	target->bfmeDescribe(&flags);

	m_bfmeSink->bfmeAccept(target);
}
