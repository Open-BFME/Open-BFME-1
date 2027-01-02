// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: LargeGroupAudioUnusedKnownKeys' copy constructor, retail
// 0x003CD590, 87 bytes. The body carried only a machine byte-dump row; the
// symbols.csv pin names it, and the base constructor, the member constructor
// and the vtable are all pinned with this row.
//
// Three steps and nothing else: the base is copy-constructed from the source,
// the class's own vtable goes over the base one, and the member at +0x0C is
// copy-constructed from the source's. The source pointer is used twice, once as
// itself for the base and once biased by twelve for the member.
//
// The unwind slot is written once, for the base, just before the member's
// constructor -- the only call here that can throw once something is standing.

class LargeGroupAudioKeyMap
{
public:
	LargeGroupAudioKeyMap(const LargeGroupAudioKeyMap &other);	// ILT 0x0002F06D
	~LargeGroupAudioKeyMap();

private:
	void *m_bfmeData;
};

class LargeGroupAudioUnusedKnownKeysBaseBodyView {};
extern "C" void __identifier( "??1Overridable@@MAE@XZ" )() throw( ... );

class __declspec( novtable ) LargeGroupAudioUnusedKnownKeysBase
{
public:
	// The matched body this destructor reaches, still filed under another name.
	virtual ~LargeGroupAudioUnusedKnownKeysBase()
	{
		union { void ( *symbol )(); void ( LargeGroupAudioUnusedKnownKeysBaseBodyView::*member )(); } call;
		call.symbol = &__identifier( "??1Overridable@@MAE@XZ" );
		( ( ( LargeGroupAudioUnusedKnownKeysBaseBodyView * )( void * )this )->*call.member )();
	}

private:
	char m_bfmePad[0x0C - 0x04];
};

// ILT 0x0001DE26 takes the source address as a single word and resets the override link.
class Rva000948E0 : public LargeGroupAudioUnusedKnownKeysBase
{
public:
	Rva000948E0(int source);
};

class LargeGroupAudioUnusedKnownKeys : public Rva000948E0
{
public:
	LargeGroupAudioUnusedKnownKeys(const LargeGroupAudioUnusedKnownKeys &other);

	virtual ~LargeGroupAudioUnusedKnownKeys();

private:
	LargeGroupAudioKeyMap m_bfmeKeys;			// +0x0C
};

// ??0LargeGroupAudioUnusedKnownKeys@@QAE@ABV0@@Z
LargeGroupAudioUnusedKnownKeys::LargeGroupAudioUnusedKnownKeys(
		const LargeGroupAudioUnusedKnownKeys &other) :
	Rva000948E0(reinterpret_cast<int>(&other)),
	m_bfmeKeys(other.m_bfmeKeys)
{
}
