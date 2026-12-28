// Six more bodies in two shapes.
//
// 0x004410A0, 0x0077F000 and 0x007892D0 are three no-argument member calls in
// a row on the same this: esi holds it across the first two calls and the
// third is in tail position, so it becomes a jump after esi is popped.
//
// 0x008A0D60, 0x008C5B30 and 0x008C5C00 free a buffer only when it exists,
// passing the element count at +0x04 scaled by four; the scale is a shl, so
// the count is a count and not a byte size.

extern "C" void __identifier("?drawFloatingText@InGameUI@@IAEXXZ")() throw(...);
extern "C" void __identifier("?handleRadiusCursor@InGameUI@@IAEXXZ")() throw(...);
extern "C" void __identifier("?updateAndDrawWorldAnimations@InGameUI@@IAEXXZ")() throw(...);

class Gen_004410A0
{
public:
	void bfmeRun(void);

private:
	__forceinline void bfmeStep1(void)
	{
		union { void (*symbol)(); void (Gen_004410A0::*member)(); } call;
		call.symbol = &__identifier("?handleRadiusCursor@InGameUI@@IAEXXZ");
		(this->*call.member)();
	}					// ILT 0x000459CB
	__forceinline void bfmeStep2(void)
	{
		union { void (*symbol)(); void (Gen_004410A0::*member)(); } call;
		call.symbol = &__identifier("?drawFloatingText@InGameUI@@IAEXXZ");
		(this->*call.member)();
	}					// ILT 0x0000B613
	__forceinline void bfmeStep3(void)
	{
		union { void (*symbol)(); void (Gen_004410A0::*member)(); } call;
		call.symbol = &__identifier("?updateAndDrawWorldAnimations@InGameUI@@IAEXXZ");
		(this->*call.member)();
	}					// ILT 0x0002E8CA
};

extern "C" void __identifier( "?bfmeGo1058E@BfmeE1058@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?tossEmitters@W3DTankDraw@@IAEXXZ" )() throw( ... );
extern "C" void __identifier( "?createEmitters@W3DTankDraw@@IAEXXZ" )() throw( ... );
class Gen_0077F000
{
public:
	void bfmeRun(void);

private:
	__forceinline void bfmeStep1(  )
	{
		union { void (*symbol)(); void (Gen_0077F000::*member)(  ); } call;
		call.symbol = &__identifier( "?bfmeGo1058E@BfmeE1058@@QAEXXZ" );
		(this->*call.member)(  );
	}					// ILT 0x00039428
	__forceinline void bfmeStep2(  )
	{
		union { void (*symbol)(); void (Gen_0077F000::*member)(  ); } call;
		call.symbol = &__identifier( "?tossEmitters@W3DTankDraw@@IAEXXZ" );
		(this->*call.member)(  );
	}					// ILT 0x0002398E
	__forceinline void bfmeStep3(  )
	{
		union { void (*symbol)(); void (Gen_0077F000::*member)(  ); } call;
		call.symbol = &__identifier( "?createEmitters@W3DTankDraw@@IAEXXZ" );
		(this->*call.member)(  );
	}					// ILT 0x0001B32E
};

extern "C" void __identifier("?load@Rva00785930@@QAEXXZ")() throw(...);
extern "C" void __identifier("?enumerateGeometry@Rva00789010Owner@@QAEXXZ")() throw(...);

class Gen_007892D0
{
public:
	void bfmeRun(void);

private:
	__forceinline void bfmeStep1(void)
	{
		union { void (*symbol)(); void (Gen_007892D0::*member)(); } call;
		call.symbol = &__identifier("?load@Rva00785930@@QAEXXZ");
		(this->*call.member)();
	}					// ILT 0x000270FC
	void bfmeStep2(void);					// ILT 0x0003879E
	__forceinline void bfmeStep3(void)
	{
		union { void (*symbol)(); void (Gen_007892D0::*member)(); } call;
		call.symbol = &__identifier("?enumerateGeometry@Rva00789010Owner@@QAEXXZ");
		(this->*call.member)();
	}					// ILT 0x0004264A
};

struct BfmeRefBlock
{
	unsigned short m_bfmeRefCount;				// +0x00
};

struct BfmeReleaseTable
{
	void (*m_bfmeReserved)(void *block);			// +0x00
	void (*m_bfmeRelease)(void *block);			// +0x04
};

extern BfmeReleaseTable *TheBfmeReleaseTable;			// 0x01337A30

class Gen_00891B80
{
public:
	void bfmeRelease(void);

private:
	BfmeRefBlock *m_bfmeBlock;
};

class Gen_00892890
{
public:
	void bfmeRelease(void);

private:
	BfmeRefBlock *m_bfmeBlock;
};

class Gen_008AD330
{
public:
	void bfmeRelease(void);

private:
	BfmeRefBlock *m_bfmeBlock;
};

extern void (__cdecl *TheBfmeFree)(void *buffer, unsigned int bytes);	// data_rows 0x01337830	// 0x01337830
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int bytes);	// 0x01337828

class Gen_008A0D60
{
public:
	Gen_008A0D60(int count);
	void bfmeFreeBuffer(void);

private:
	int m_bfmeHead;
	int m_bfmeCount;					// +0x04
	void *m_bfmeBuffer;					// +0x08
};

class Gen_008C5B30
{
public:
	void bfmeFreeBuffer(void);

private:
	char m_bfmeHead[4];
	int m_bfmeCount;					// +0x04
	void *m_bfmeBuffer;					// +0x08
};

class Gen_008C5C00
{
public:
	void bfmeFreeBuffer(void);

private:
	char m_bfmeHead[4];
	int m_bfmeCount;					// +0x04
	void *m_bfmeBuffer;					// +0x08
};

// ?bfmeRun@Gen_004410A0@@QAEXXZ
void Gen_004410A0::bfmeRun(void)
{
	bfmeStep1();
	bfmeStep2();
	bfmeStep3();
}

// ?bfmeRun@Gen_0077F000@@QAEXXZ
void Gen_0077F000::bfmeRun(void)
{
	bfmeStep1();
	bfmeStep2();
	bfmeStep3();
}

// ?bfmeRun@Gen_007892D0@@QAEXXZ
void Gen_007892D0::bfmeRun(void)
{
	bfmeStep1();
	bfmeStep2();
	bfmeStep3();
}

// ??0Gen_008A0D60@@QAE@H@Z
// 0x008A0D30, two bodies ahead of bfmeFreeBuffer: the allocating side of the
// same buffer, with count*4 bytes from the allocator beside the free pointer.
Gen_008A0D60::Gen_008A0D60(int count)
{
	m_bfmeHead = 0;
	m_bfmeCount = count;
	m_bfmeBuffer = Rva008C5D70Alloc(count * 4);
}

// ?bfmeFreeBuffer@Gen_008A0D60@@QAEXXZ
void Gen_008A0D60::bfmeFreeBuffer(void)
{
	if (m_bfmeBuffer)
		TheBfmeFree(m_bfmeBuffer, m_bfmeCount * 4);
}

// ?bfmeFreeBuffer@Gen_008C5B30@@QAEXXZ
void Gen_008C5B30::bfmeFreeBuffer(void)
{
	if (m_bfmeBuffer)
		TheBfmeFree(m_bfmeBuffer, m_bfmeCount * 4);
}

// ?bfmeFreeBuffer@Gen_008C5C00@@QAEXXZ
void Gen_008C5C00::bfmeFreeBuffer(void)
{
	if (m_bfmeBuffer)
		TheBfmeFree(m_bfmeBuffer, m_bfmeCount * 4);
}
