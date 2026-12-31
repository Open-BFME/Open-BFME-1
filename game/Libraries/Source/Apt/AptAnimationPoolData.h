#ifndef APT_ANIMATION_POOL_DATA_H
#define APT_ANIMATION_POOL_DATA_H

// BFME 1 pool reached through the pointer at VA 013377D8.
// The two views of the 512 entries share the same 0x800 bytes.
// PreDestroy scans by pointer and remove scans four pointers at a time.
class Rva008A0E00Value
{
public:
	virtual void slot0();
	virtual void release();
};

struct Rva008A0E00Record
{
	Rva008A0E00Value *m_value;
	void *m_field1;
	void *m_field2;
	void *m_field3;
};

class Rva008A0E00Owner
{
public:
	int remove(void *key);

	int m_count;
	union
	{
		Rva008A0E00Record m_records[128];
		void *m_entries[0x200];
	};
};

class BfmeItemHH
{
public:
	virtual void bfmeSpare000HH(void) = 0;
	virtual void release(void) = 0;
};

struct BfmeSlotHH
{
	BfmeItemHH *m_value;			// 0x00
	unsigned char m_bfmeBody[0x18];		// 0x04
};

class Rva008A1460Releasable
{
public:
	virtual void slot0();
	virtual void release();
};

struct Rva008A15F0Timer;

struct Rva008A1460Tail
{
	void *m_value;
	Rva008A15F0Timer *m_buckets;
	int m_count;
};

// The list count and entries are at +818 and +81C. The timers start
// at +122C, with the record pointer at +1230 and the count at +1234.
// Only the prefix used by these methods is described.
class AptAnimationPoolData
{
public:
	void PreDestroy(void);
	void bfmeClearHH(void);
	void removeFromBIL(BfmeItemHH *item);
	void tickIntervalTimers(int elapsed);

private:
	Rva008A15F0Timer &recordAt(int i);

	char m_padding[0x14];
	Rva008A0E00Owner m_owner;
	int m_vectorCount;
	BfmeSlotHH *m_vector;
	int m_vectorUnused;
	Rva008A1460Releasable *m_values[0x40];
	int m_valuesGap;
	Rva008A1460Releasable *m_moreValues[0x40];
	char m_padding2[0x804];
	Rva008A1460Tail m_tail;
};

#endif
