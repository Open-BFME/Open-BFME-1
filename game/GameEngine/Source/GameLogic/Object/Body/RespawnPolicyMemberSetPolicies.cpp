// cl: /DNDEBUG /MD /EHsc
//
// RespawnPolicyMember::setPolicies (address in the name, because the retail
// thunk table rules out this spelling as the original name), retail 0x0039FBA0, 421 bytes.
//
// Named by the already-matched RespawnBodyModuleData constructor, whose REL32
// lands on ILT 0x0000D3E1 and follows to this body. The member is a single
// attribute-pool handle. The body releases a live handle, builds a scratch
// 0x88-byte entry, merges the two by-value six-dword policies into it, marks
// it kind 1, enables it when the first policy has any bit set, and interns it.
//
// The kind and enabled stores come before the two merges in the source. With
// them after, the compiler has a third register free for the merges and
// schedules them two at a time.

typedef unsigned int UnsignedInt;

enum { BFME_NO_ATTRIBUTE_HANDLE = 0xFFFFFFFF };

struct RespawnPolicy
{
	void set(const RespawnPolicy &other)
	{
		for (UnsignedInt i = 0; i < 6; ++i)
			values[i] |= other.values[i];
	}
	bool any() const
	{
		for (UnsignedInt i = 0; i < 6; ++i)
			if (values[i] != 0)
				return true;
		return false;
	}

	UnsignedInt values[6];
};

class Gen00043699
{
public:
	Gen00043699();
	~Gen00043699();

	unsigned char m_head[0x48];
	RespawnPolicy m_firstPlain;
	RespawnPolicy m_secondPlain;
	UnsignedInt m_kind;
	UnsignedInt m_index;
	bool m_enabled;
	unsigned char m_pad[3];
	UnsignedInt m_useCount;
};

struct BfmeAttributePool
{
	Gen00043699 *m_bfmeStart;
	Gen00043699 *m_bfmeFinish;
};

// Rva00C6B2C0PoolInitialization.cpp owns the 12-byte pool cell at VA 012F1000.
struct Rva00EF1000Storage;
extern Rva00EF1000Storage Rva00EF1000Global;
#define TheBfmeAttributePool (reinterpret_cast<BfmeAttributePool &>(Rva00EF1000Global))
extern UnsignedInt bfmeInternAttributeEntry(Gen00043699 *entry);

class RespawnPolicyMember
{
public:
	void setPoliciesRva0039FBA0(RespawnPolicy first, RespawnPolicy second);

private:
	UnsignedInt m_handle;
};

// ?setPoliciesRva0039FBA0@RespawnPolicyMember@@QAEXURespawnPolicy@@0@Z
void RespawnPolicyMember::setPoliciesRva0039FBA0(RespawnPolicy first, RespawnPolicy second)
{
	if (m_handle != BFME_NO_ATTRIBUTE_HANDLE)
	{
		if (m_handle <= (UnsignedInt)(TheBfmeAttributePool.m_bfmeFinish
				- TheBfmeAttributePool.m_bfmeStart))
		{
			--TheBfmeAttributePool.m_bfmeStart[m_handle].m_useCount;
			m_handle = BFME_NO_ATTRIBUTE_HANDLE;
		}
	}

	Gen00043699 entry;
	entry.m_enabled = false;
	entry.m_kind = 1;
	entry.m_firstPlain.set(first);
	entry.m_secondPlain.set(second);
	if (first.any())
		entry.m_enabled = true;
	m_handle = bfmeInternAttributeEntry(&entry);
}
