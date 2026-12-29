// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: retail 0x003CD4B0, 168 bytes. Placement between the exact
// default and copy constructors, plus their shared +0x04/+0x08/+0x0C layout,
// proves the owner. The method name remains behavior-derived because the
// executable carries no surviving spelling for this return-by-value collector.

class LargeGroupAudioKeyMap
{
public:
	LargeGroupAudioKeyMap(void);
	LargeGroupAudioKeyMap(const LargeGroupAudioKeyMap &other);
	~LargeGroupAudioKeyMap(void);

	void bfmeMerge(const LargeGroupAudioKeyMap &other);

private:
	void *m_bfmeData[3];
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0001e84e@@YAXXZ
// (game/gen_small/thunks_014.cpp, matched gen-thunk, target 0x007d3ba0), so bind it there.
#pragma comment(linker, "/alternatename:??0LargeGroupAudioKeyMap@@QAE@XZ=?j_0001e84e@@YAXXZ")
// Nothing defines this name either; its pin is the five-byte ILT ?j_000181c9@@YAXXZ
// (game/gen_small/thunks_011.cpp, matched gen-thunk, target 0x007d4490).
#pragma comment(linker, "/alternatename:??1LargeGroupAudioKeyMap@@QAE@XZ=??1LGA_MemberObj@@QAE@XZ")

class Rva003CD390KeySource
{
public:
	LargeGroupAudioKeyMap bfmeCollectKeyMap(void);
};

class LargeGroupAudioUnusedKnownKeys
{
public:
	LargeGroupAudioKeyMap bfmeCollectKeyMap(void);

private:
	void *m_bfmeVtable;					// +0x00
	LargeGroupAudioUnusedKnownKeys *m_next;			// +0x04
	bool m_isOverride;					// +0x08
	Rva003CD390KeySource **m_keysBegin;			// +0x0C
	Rva003CD390KeySource **m_keysEnd;			// +0x10
	Rva003CD390KeySource **m_keysCapacity;			// +0x14
};

// ?bfmeCollectKeyMap@LargeGroupAudioUnusedKnownKeys@@QAE?AVLargeGroupAudioKeyMap@@XZ
LargeGroupAudioKeyMap LargeGroupAudioUnusedKnownKeys::bfmeCollectKeyMap(void)
{
	LargeGroupAudioKeyMap result;

	Rva003CD390KeySource **it = m_keysBegin;
	Rva003CD390KeySource **end = m_keysEnd;

	for (; it != end; ++it)
		result.bfmeMerge((*it)->bfmeCollectKeyMap());

	return result;
}
