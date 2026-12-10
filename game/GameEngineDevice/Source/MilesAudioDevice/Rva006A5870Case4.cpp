// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
#define _STLP_USE_OWN_NAMESPACE 1

#include <deque>

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile *);

class RefCountedPlayingAudio
{
public:
	virtual ~RefCountedPlayingAudio();
	void Add_Ref() { InterlockedIncrement(&m_refCount); }
	void Release_Ref()
	{
		if (InterlockedDecrement(&m_refCount) <= 0)
			delete this;
	}
private:
	long m_refCount;
};

class PlayingAudio : public RefCountedPlayingAudio {};

class PlayingAudioRef
{
public:
	PlayingAudioRef() : m_ptr(0) {}
	PlayingAudioRef(const PlayingAudioRef &other) : m_ptr(other.m_ptr)
	{
		if (m_ptr)
			m_ptr->Add_Ref();
	}
	~PlayingAudioRef()
	{
		if (m_ptr)
			m_ptr->Release_Ref();
	}
private:
	PlayingAudio *m_ptr;
};

typedef _STL::deque<PlayingAudioRef> PlayingAudioDeque;

struct Rva006B9320Field
{
	char m_pad00[0x28];
	int m_field28;
	char m_pad2c[0x18];
	unsigned char m_flag44;
	char m_pad45[0x1f];
	int m_field64;
};

struct Rva006B9320Request
{
	int m_action;
	Rva006B9320Field *m_field;
	void *m_payload;
	char m_pad0c[4];
	unsigned char m_flag10;
	unsigned char m_flag11;
};

class AudioEventRTS
{
public:
	bool getIsLogicalAudio() const;
};


class Gen_006A6AF0
{
public:
	void bfmePrep(int a, int c);
};
// Nothing defines this name; its pin is the five-byte ILT ?j_000299a1@@YAXXZ
// (game/gen_small/thunks_019.cpp, matched gen-thunk, target 0x00a9f5d0), so bind it there.
#pragma comment(linker, "/alternatename:?bfmePrep@Gen_006A6AF0@@QAEXHH@Z=?j_000299a1@@YAXXZ")

class Rva006A56A0
{
public:
	void rva006A56A0(int a, int b, int c);
};
// Nothing defines this view's name; the 237-byte retail body at 0x006A56A0 is the
// matched gen-dump ?d_006a56a0@@YAXXZ (game/gen_asm/d_006a0bb0.asm), so bind it there.
#pragma comment(linker, "/alternatename:?rva006A56A0@Rva006A56A0@@QAEXHHH@Z=?d_006a56a0@@YAXXZ")

class Rva006A5870
{
public:
	void case4(Rva006B9320Request *request);

private:
	char m_bfmePad[0x9D4];
	PlayingAudioDeque m_bfmeCells[6];
	int m_bfmeMap[1];
};

// ?case4@Rva006A5870@@QAEXPAURva006B9320Request@@@Z
void Rva006A5870::case4(Rva006B9320Request *request)
{
	Rva006B9320Field *field = request->m_field;
	int b = field->m_field64;
	int a = field->m_field28;

	if (m_bfmeMap[a] == b)
	{
		((Gen_006A6AF0 *)this)->bfmePrep(a, !request->m_flag10);
		field = request->m_field;
		((Rva006A56A0 *)this)->rva006A56A0(a, b, !((AudioEventRTS *)field)->getIsLogicalAudio());
		return;
	}

	if (!m_bfmeCells[b + a * 2].empty())
		m_bfmeCells[b + a * 2].pop_back();
}

// The matched request dispatcher, Rva006B9320RequestDispatch.cpp, calls the five byte import linkage table (ILT) stub at 0x00012C4C, whose jump reaches this body.
// The symbol pin table targets/game/reverse/symbols.csv has no owner name for that ILT, so this class keeps its RVA in the name.
// The bfmePrep pin at ILT 0x000299A1 and the PlayingAudioRef deque pin at 0x0001309D support the helper and pop operation.
class Rva006A5950
{
public:
	void case2(Rva006B9320Request *request);

private:
	char m_pad00[0x9D4];
	PlayingAudioDeque m_cellDequesAt009D4[6];
	int m_valueAt00AC4[1];
};

// ?case2@Rva006A5950@@QAEXPAURva006B9320Request@@@Z
void Rva006A5950::case2(Rva006B9320Request *request)
{
	Rva006B9320Field *field = request->m_field;
	int a = field->m_field28;
	int b = field->m_field64;

	if (m_valueAt00AC4[a] == b)
	{
		((Gen_006A6AF0 *)this)->bfmePrep(a, !request->m_flag10);
		return;
	}

	if (!m_cellDequesAt009D4[b + a * 2].empty())
		m_cellDequesAt009D4[b + a * 2].pop_back();
}
