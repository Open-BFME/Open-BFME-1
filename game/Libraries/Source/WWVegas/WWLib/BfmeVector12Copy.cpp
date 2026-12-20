// Copy construction for a vector-like owner of 12-byte records.  Retail
// reuses the incoming argument's stack slot for the allocator temporary.

struct BfmeRecord12DK
{
	int words[3];
};

struct BfmeAllocatorDK
{
	int state;
};

class BfmeVector12DK
{
public:
	BfmeVector12DK(const BfmeVector12DK &other);
	BfmeAllocatorDK *bfmeGetAllocator(BfmeAllocatorDK *result) const;
	// Nothing defines this name; its pin is the five-byte ILT ?j_00008580@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeGetAllocator@BfmeVector12DK@@QBEPAUBfmeAllocatorDK@@PAU2@@Z=?j_00008580@@YAXXZ")
	void bfmeInitialize(int count, const BfmeAllocatorDK *allocator);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00028b28@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeInitialize@BfmeVector12DK@@QAEXHPBUBfmeAllocatorDK@@@Z=?j_00028b28@@YAXXZ")

private:
	BfmeRecord12DK *m_start;
	BfmeRecord12DK *m_finish;
	BfmeRecord12DK *m_end;
};

// Retail calls the five-byte ILT entry for 0x1924e0 with this signature.
void j_00020ce3();
typedef BfmeRecord12DK * (__cdecl *BfmeCopyRecords12DKCall)(
	BfmeRecord12DK *first,
	BfmeRecord12DK *last,
	BfmeRecord12DK *result,
	BfmeAllocatorDK *allocator);

// ??0BfmeVector12DK@@QAE@ABV0@@Z
BfmeVector12DK::BfmeVector12DK(const BfmeVector12DK &other)
{
	BfmeAllocatorDK allocator;
	BfmeAllocatorDK *allocatorPtr = other.bfmeGetAllocator(&allocator);
	bfmeInitialize(other.m_finish - other.m_start, allocatorPtr);
	m_finish = reinterpret_cast<BfmeCopyRecords12DKCall>(j_00020ce3)(
		other.m_start, other.m_finish, m_start, &allocator);
}
