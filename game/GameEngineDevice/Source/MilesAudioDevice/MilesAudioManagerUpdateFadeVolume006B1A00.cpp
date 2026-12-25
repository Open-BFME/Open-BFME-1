// ?rva006B1A00@Rva006B1B40MilesAudioManager@@QAEXPAVRva006B1B40PlayingAudioRef@@@Z
//
// Retail 0x006B1A00 (252 B): BFME Miles fading-audio volume update, reached by the
// fading-list processor at 0x006B2FC0 (two call sites). A sibling of the
// PlayingAudio sample-start helper 0x006B1B40 (same compute()/fade shape,
// same PlayingAudio/PlayingAudioRef/AudioSettings layout). Type dispatch
// (playing->m_type) mirrors ZH's MilesAudioManager::processFadingList
// switch(playing->m_type) for cases PAT_Sample(0)/PAT_3DSample(1)/
// PAT_Stream, but BFME preserves the sample/stream's live pan (queries it
// via the Miles getter before the setter, using the *real* mss32.dll import
// names read straight from the PE import directory: AIL_sample_volume_pan
// and AIL_stream_volume_pan are the GET variants) instead of ZH's hardcoded
// 0.5f, and inserts a new, BFME-only m_type==2 case *before* ZH's
// PAT_Stream (which shifts to m_type==3 here): it looks up a 3D-sample
// handle from a per-instance 0x40-byte-stride table at this+0xb44, indexed
// by the PlayingAudio's m_sample field reinterpreted as an integer, then
// shares the m_type==1 tail (null check + AIL_set_3D_sample_volume). No ZH
// counterpart names the m_type==2 case, so the method identity stays
// address-derived.
//
// The landing shape is a switch with explicit case 1 (direct sample handle),
// case 2 (slot-table lookup) and default: return. MSVC 7.1 emits retail's
// "dec eax; je case1Tail; dec eax; jne default" dispatch with case1's mov
// sitting physically first and the case-2 path jumping into its middle.
// Earlier forms (plain if/else, if/else on --type, switch with case 2 plus
// default only) all came out 251 B with 45 differing bytes confined to that
// dispatch.

#include "../../../GameEngine/Include/Common/ScalarTypes/Real.h"

typedef void *HSAMPLE;
typedef void *H3DSAMPLE;
typedef void *HSTREAM;

extern "C" __declspec(dllimport) void __stdcall AIL_sample_volume_pan(
	HSAMPLE sample, Real *volume, Real *pan);
extern "C" __declspec(dllimport) void __stdcall AIL_set_sample_volume_pan(
	HSAMPLE sample, Real volume, Real pan);
extern "C" __declspec(dllimport) void __stdcall AIL_set_3D_sample_volume(
	H3DSAMPLE sample, Real volume);
extern "C" __declspec(dllimport) void __stdcall AIL_stream_volume_pan(
	HSTREAM stream, Real *volume, Real *pan);
extern "C" __declspec(dllimport) void __stdcall AIL_set_stream_volume_pan(
	HSTREAM stream, Real volume, Real pan);

#define Rva006B1B40One (1.0f)
#define Rva006B1B40Zero (0.0f)

class Rva006B1B40AudioEvent;

class Rva006B1B40RefCountClass
{
public:
	virtual ~Rva006B1B40RefCountClass();

private:
	volatile long m_refCount;
};

class Rva006B1B40PlayingAudio : public Rva006B1B40RefCountClass
{
public:
	HSAMPLE m_sample;
	int m_type;
	int m_status;
	Rva006B1B40AudioEvent *m_event;
	void *m_file;
	char m_pad1c[0x0c];
	Real m_fadeFrame;
};

class Rva006B1B40PlayingAudioRef
{
public:
	Rva006B1B40PlayingAudio *m_ptr;
	Rva006B1B40PlayingAudio *operator->(void) const
	{
		return m_ptr;
	}
};

struct Rva006B1B40AudioSettings
{
	char m_pad00[0x3c];
	int m_fadeAudioFrames;
};

class Rva006AE150Argument;
class Rva006AE150Owner
{
public:
	virtual void rva006AE150UnusedVirtual(void) {}
	Real compute(Rva006AE150Argument *argument, int apply);

private:
	char m_basePad[8];
};

struct Rva006B1A00TableEntry
{
	char m_pad0[4];
	void *m_slot;
	char m_pad8[0x38];
};

class Rva006B1B40MilesAudioManager : public Rva006AE150Owner
{
public:
	void rva006B1A00(Rva006B1B40PlayingAudioRef *playingRef);

private:
	Rva006B1B40AudioSettings *m_audioSettings;
	char m_pad10[0xb34];
	Rva006B1A00TableEntry *m_slotTable;
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in MilesAudioManagerStopChain.cpp.
inline __declspec(noinline) void Rva006B1B40MilesAudioManager::rva006B1A00(
	Rva006B1B40PlayingAudioRef *playingRef)
{
	Rva006B1B40AudioEvent *event = playingRef->m_ptr->m_event;
	Real volume = compute((Rva006AE150Argument *)event, 1);
	Real fade = 1.0f - ((Real)playingRef->m_ptr->m_fadeFrame /
		(Real)m_audioSettings->m_fadeAudioFrames);
	if (fade < Rva006B1B40Zero)
		fade = Rva006B1B40Zero;
	else if (fade > Rva006B1B40One)
		fade = Rva006B1B40One;
	volume = volume * fade;

	Real pan;
	int type = playingRef->m_ptr->m_type;
	if (type == 0)
	{
		HSAMPLE sample = playingRef->m_ptr->m_sample;
		AIL_sample_volume_pan(sample, 0, &pan);
		sample = playingRef->m_ptr->m_sample;
		AIL_set_sample_volume_pan(sample, volume, pan);
		return;
	}

	if (type == 1 || type == 2)
	{
		H3DSAMPLE sample3D;
		switch (type)
		{
		case 1:
			sample3D = (H3DSAMPLE)playingRef->m_ptr->m_sample;
			break;
		case 2:
		{
			int index = (int)(long)playingRef->m_ptr->m_sample;
			sample3D = m_slotTable[index].m_slot;
			break;
		}
		default:
			return;
		}
		if (sample3D)
			AIL_set_3D_sample_volume(sample3D, volume);
		return;
	}

	if (type == 3)
	{
		HSTREAM stream = (HSTREAM)playingRef->m_ptr->m_sample;
		AIL_stream_volume_pan(stream, 0, &pan);
		stream = (HSTREAM)playingRef->m_ptr->m_sample;
		AIL_set_stream_volume_pan(stream, volume, pan);
	}
}

// ?forceRva006B1B40MilesAudioManagerRva006B1A00@@YAPAXXZ absent-from-retail
void *forceRva006B1B40MilesAudioManagerRva006B1A00()
{
	void (Rva006B1B40MilesAudioManager::*function)(Rva006B1B40PlayingAudioRef *playingRef) = &Rva006B1B40MilesAudioManager::rva006B1A00;
	return *(void **)&function;
}
