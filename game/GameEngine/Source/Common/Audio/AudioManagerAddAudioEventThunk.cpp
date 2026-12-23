// cl: /DNDEBUG /MD /GX- /O2 /Ob2
// readable body of ?addAudioEvent@AudioManager@@: game/GameEngine/Source/Common/Audio/GameAudio.cpp

// Open-BFME5: AudioManager::addAudioEvent
// Retail 19B: push defaults (1,1,0) then event; thiscall impl; ret 4.

class AudioEventRTS;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameAudio.h
class AudioManager
{
public:
	virtual unsigned int addAudioEvent(const AudioEventRTS *event);
};

// ILT thunk to the shared implementation at 0x006B9500.
extern "C" void __cdecl __identifier("?j_00020b08@@YAXXZ")();

// ?addAudioEvent@AudioManager@@UAEIPBVAudioEventRTS@@@Z
unsigned int AudioManager::addAudioEvent(const AudioEventRTS *event)
{
	union { void (*raw)(); unsigned int (AudioManager::*member)(const AudioEventRTS *, int, int, int); }
		dispatch = { __identifier("?j_00020b08@@YAXXZ") };
	return (this->*dispatch.member)(event, 0, 1, 1);
}
