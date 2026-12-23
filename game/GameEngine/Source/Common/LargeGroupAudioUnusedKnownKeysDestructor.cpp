// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: LargeGroupAudioUnusedKnownKeys' destructor, retail 0x003CDED0,
// 95 bytes. The derived vftable at 0x010EE0FC points through the scalar
// deleting destructor at 0x003CDEA0 to this body. Retail destroys the +0x0C
// key-map member, installs the base vftable, deletes the chained override at
// +0x04 through its virtual destructor, and clears the link.

// The +0x0C member's retail destructor body is defined as LGA_MemberObj at
// 0x003D4490, so this local view uses that exact linker identity.
class LGA_MemberObj
{
public:
	~LGA_MemberObj(void);

private:
	void *m_bfmeData[3];
};

extern "C" const void *__identifier("??_7LargeGroupAudioUnusedKnownKeysBase@@6B@")[];

class __declspec(novtable) LargeGroupAudioUnusedKnownKeysBaseView
{
public:
	virtual ~LargeGroupAudioUnusedKnownKeysBaseView(void)
	{
		*(const void ***)this = __identifier("??_7LargeGroupAudioUnusedKnownKeysBase@@6B@");
		if (m_nextOverride)
			delete m_nextOverride;

		m_nextOverride = 0;
	}

private:
	LargeGroupAudioUnusedKnownKeysBaseView *m_nextOverride;
	bool m_isOverride;
};

class __declspec(novtable) LargeGroupAudioUnusedKnownKeys :
	public LargeGroupAudioUnusedKnownKeysBaseView
{
public:
	virtual ~LargeGroupAudioUnusedKnownKeys(void);

private:
	LGA_MemberObj m_bfmeKeys;
};

// ??1LargeGroupAudioUnusedKnownKeys@@UAE@XZ
LargeGroupAudioUnusedKnownKeys::~LargeGroupAudioUnusedKnownKeys(void)
{
}
