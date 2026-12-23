// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

// Drawable method at retail 0x004175F0, 231 bytes: the audio-event info of the
// drawable's second ambient sound for a body damage state.
//
// Drawable::startAmbientSound (0x00417710) feeds its +0x148 sound slot from it
// through ILT 0x000089FE, passing its own Drawable receiver. The selection is
// the fallback Zero Hour's Drawable::startAmbientSound spells out: take the
// sound of the damage state, and when a damaged state (neither pristine nor
// rubble) has none, take the pristine one. The four sound slots are 0x5B..0x5E;
// 0x00417260 and 0x004172A0 are the out-of-line copies of such a selector.
// The method's own name is not recovered, so it stays address-derived.

#include "ascii_string.h"

typedef int Int;
typedef long Long;

extern "C" __declspec(dllimport) Long __stdcall InterlockedIncrement(Long volatile *addend);
extern "C" __declspec(dllimport) Long __stdcall InterlockedDecrement(Long volatile *addend);

// The first test reads the name's header inline, while the pristine one calls
// the out-of-line isNotEmpty (0x0005E510).
template <> inline bool StringBase<char>::isEmpty() const
{
	return m_data == 0 || m_data->length == 0;
}

enum BodyDamageType
{
	BODY_PRISTINE,
	BODY_DAMAGED,
	BODY_REALLYDAMAGED,
	BODY_RUBBLE
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AudioEventInfo.h
class AudioEventInfo
{
public:
	virtual ~AudioEventInfo();

	void addRef() { InterlockedIncrement(&m_refCount); }
	void releaseRef()
	{
		if (InterlockedDecrement(&m_refCount) <= 0)
			delete this;
	}

	Long m_refCount;				// +0x04
};

// One owning pointer. The copy constructor out of line is retail 0x000B97D0.
class AudioEventInfoRef
{
public:
	AudioEventInfoRef() : m_info(0) { }
	AudioEventInfoRef(const AudioEventInfoRef &other) : m_info(other.m_info)
	{
		if (m_info)
			m_info->addRef();
	}
	~AudioEventInfoRef()
	{
		if (m_info)
			m_info->releaseRef();
	}

	AudioEventInfo *m_info;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AudioEventRTS.h
class AudioEventRTS
{
public:
	virtual ~AudioEventRTS();

	AsciiString m_filenameToLoad;			// +0x04
	AudioEventInfoRef m_eventInfo;			// +0x08
	Int m_playingHandle;				// +0x0C
	Int m_killThisHandle;				// +0x10
	AsciiString m_eventName;			// +0x14
};

extern AudioEventRTS BfmeTheEmptyAudioEvent;

struct Rva005A00B0AudioClient
{
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
	virtual void slot60(); virtual void slot64(); virtual void slot68(); virtual void slot6C();
	virtual void slot70(); virtual void slot74(); virtual void slot78(); virtual void slot7C();
	virtual void slot80(); virtual void slot84(); virtual void slot88(); virtual void slot8C();
	virtual void slot90(); virtual void slot94(); virtual void slot98(); virtual void slot9C();
	virtual void slotA0(); virtual void slotA4(); virtual void slotA8();
	virtual void slotAC(const AudioEventRTS *event) const;	// fills m_eventInfo
};

extern Rva005A00B0AudioClient *TheAudioClientUpdate;

// The ledger's owner of the per-unit sound lookup at 0x00416F20. The body reads
// a template override at +0x04 and a module list at +0x150, both of which the
// Drawable receiver passed here has.
class ThingTemplate
{
public:
	void *getPerUnitFx(Int index) const;		// ILT 0x0000286A
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Drawable.h
class Drawable
{
public:
	AudioEventInfoRef rva004175F0AmbientInfo(BodyDamageType dt);	// ILT 0x000089FE

private:
	const AudioEventRTS *getPerUnitSound(Int index) const
	{
		const AudioEventRTS *sound = (const AudioEventRTS *)reinterpret_cast<const ThingTemplate *>(this)->getPerUnitFx(index);
		if (sound)
			return sound;
		return &BfmeTheEmptyAudioEvent;
	}

	const AudioEventRTS *getPerUnitSoundByDamage(BodyDamageType dt) const
	{
		switch (dt)
		{
			case BODY_DAMAGED:
				return getPerUnitSound(0x5c);
			case BODY_REALLYDAMAGED:
				return getPerUnitSound(0x5d);
			case BODY_RUBBLE:
				return getPerUnitSound(0x5e);
			default:
				return getPerUnitSound(0x5b);
		}
	}
};

// ?rva004175F0AmbientInfo@Drawable@@QAE?AVAudioEventInfoRef@@W4BodyDamageType@@@Z
AudioEventInfoRef Drawable::rva004175F0AmbientInfo(BodyDamageType dt)
{
	const AudioEventRTS *sound = getPerUnitSoundByDamage(dt);
	if (!sound->m_eventName.isEmpty())
	{
		if (!sound->m_eventInfo.m_info)
			TheAudioClientUpdate->slotAC(sound);
		return sound->m_eventInfo;
	}

	if (dt != BODY_PRISTINE && dt != BODY_RUBBLE)
	{
		const AudioEventRTS *pristineSound = getPerUnitSound(0x5b);
		if (pristineSound->m_eventName.isNotEmpty())
		{
			if (!pristineSound->m_eventInfo.m_info)
				TheAudioClientUpdate->slotAC(pristineSound);
			return pristineSound->m_eventInfo;
		}
	}
	return AudioEventInfoRef();
}
