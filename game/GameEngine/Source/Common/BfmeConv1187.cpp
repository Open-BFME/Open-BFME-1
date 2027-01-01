// Open-BFME5 conversions.

extern "C" void * const g_bfmeV1187[5];

struct BfmePair1187
{
	BfmePair1187(void)
	{
		m_bfme00 = 0;
		m_bfme04 = 0;
	}
	int m_bfme00;
	int m_bfme04;
};

class BfmeBase1187
{
public:
	BfmeBase1187(void) { m_bfme00 = (char *)g_bfmeV1187; }
	char *volatile m_bfme00;
	volatile int m_bfme04;
};

class BfmeA1187 : public BfmeBase1187
{
public:
	BfmeA1187(void);
	void *rva00806430(unsigned int flags);
	BfmePair1187 m_bfme08[8];
};

BfmeA1187::BfmeA1187(void)
{
	m_bfme04 = 0;
}

extern "C" void *__identifier("??_7T2EmptyDtor_00806460@@6B@")[];
extern "C" void __identifier("??3Gen007F0170@@SAXPAX@Z")() throw(...);

// Open BFME 2: Code/Libraries/Source/DirtySock/Y2ScalarDeleters.cpp
// ?rva00806430@BfmeA1187@@QAEPAXI@Z
void *BfmeA1187::rva00806430(unsigned int flags)
{
 m_bfme00 = (char *)__identifier("??_7T2EmptyDtor_00806460@@6B@");
 if (flags & 1)
 {
  // Retail passes the size even though the allocator reads only the block.
  typedef void (__cdecl *SizedDelete)(void *, unsigned);
  reinterpret_cast<SizedDelete>(&__identifier("??3Gen007F0170@@SAXPAX@Z"))(this, 0x48);
 }
 return this;
}

// The tables below were only declared until now. Each slot is the matched function
// that the retail table reaches, directly or through its incremental-link entry.
// retail 0x0112C768, read from the retail image.
extern "C" void __identifier("?rva00806430@BfmeA1187@@QAEPAXI@Z")();
extern "C" void __identifier("?get@Rva00806360DwordField@@QBEHXZ")();
extern "C" void __identifier("?setValue@Rva00806400Owner@@QAEXHPAX@Z")();
extern "C" void __identifier("?addSlot@Rva008063B0Owner@@QAEXHH@Z")();
extern "C" void __identifier("?release@Rva00806400Owner@@QAEXPAX@Z")();
extern "C" void * const g_bfmeV1187[5] =
{
	(void *)&__identifier("?rva00806430@BfmeA1187@@QAEPAXI@Z"),
	(void *)&__identifier("?get@Rva00806360DwordField@@QBEHXZ"),
	(void *)&__identifier("?setValue@Rva00806400Owner@@QAEXHPAX@Z"),
	(void *)&__identifier("?addSlot@Rva008063B0Owner@@QAEXHH@Z"),
	(void *)&__identifier("?release@Rva00806400Owner@@QAEXPAX@Z"),
};
