// cl: /O2 /Ob2 /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// 0x0041ABE0, the ambient sound getters 0x00417430 and 0x004175F0, the update
// 0x00417AE0 that calls both, and the private singleton helper 0x00415C20.
// The helper returns its four-byte owning reference through EDI. Keeping it
// visible with its caller lets VC7.1 select this private ABI without assembly.
// Retail allocates 0xA4 bytes and calls ILT 0x000430CC -> 0x000B5450:
// base construction, vtable 0x010827DC, two zero fields, argument at +0xA0.
// Owner slots +0x144/+0x148 supply handles at +0x10 to audio slot +0x4C.
// Semantic owner/resource identities remain unclaimed.
#include "ascii_string.h"

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile *);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *);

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

// Identical refcount and deletion contract to Rva000B5FD0ThingRefAssign.cpp.
class RefCountedThing {
public:
 virtual ~RefCountedThing();
 void Add_Ref() { InterlockedIncrement(&m_refCount); }
 void Release_Ref() { long n = InterlockedDecrement(&m_refCount); if (n <= 0) delete this; }
 long m_refCount;
};
class Rva000B5FD0Ref {
public:
 Rva000B5FD0Ref() : m_ptr(0) {}
 Rva000B5FD0Ref(const Rva000B5FD0Ref &other) : m_ptr(other.m_ptr) {
  if (m_ptr) m_ptr->Add_Ref();
 }
 ~Rva000B5FD0Ref() { if (m_ptr) m_ptr->Release_Ref(); }
 void assign(RefCountedThing *p);
 Rva000B5FD0Ref &operator=(const Rva000B5FD0Ref &other) {
  if (this != &other) {
   if (other.m_ptr) other.m_ptr->Add_Ref();
   if (m_ptr) m_ptr->Release_Ref();
   m_ptr = other.m_ptr;
  }
  return *this;
 }
 bool operator!=(const Rva000B5FD0Ref &other) const { return m_ptr != other.m_ptr; }
 void clear() { if (m_ptr) { m_ptr->Release_Ref(); m_ptr = 0; } }
 RefCountedThing *m_ptr;
};
class Rva000B5450Thing : public RefCountedThing {
public:
 explicit Rva000B5450Thing(void *value);
 char m_rest[0xA4 - 8];
};
static __declspec(noinline) Rva000B5FD0Ref Rva00415C20()
{
 static Rva000B5FD0Ref singleton;
 if (!singleton.m_ptr) singleton.assign(new Rva000B5450Thing(0));
 return singleton;
}
// The same one owning pointer under its established name: the getter below
// returns it, and its out-of-line copy constructor is retail 0x000B97D0.
class AudioEventInfoRef
{
public:
	AudioEventInfoRef() : m_info(0) { }
	explicit AudioEventInfoRef(RefCountedThing *info) : m_info(info)
	{
		if (info)
			info->Add_Ref();
	}
	AudioEventInfoRef(const AudioEventInfoRef &other) : m_info(other.m_info)
	{
		if (m_info)
			m_info->Add_Ref();
	}
	~AudioEventInfoRef()
	{
		if (m_info) { m_info->Release_Ref(); }
	}

	RefCountedThing *m_info;
};

// The same pointer once more, for the sounds that are playing: their assignment
// is 0x00087750, while AudioEventInfoRef's own is 0x000AFA60.
class Rva00087750Ref
{
public:
	Rva00087750Ref() : m_info(0) { }
	__declspec(noinline) Rva00087750Ref &operator=(const Rva00087750Ref &other);
	~Rva00087750Ref()
	{
		if (m_info)
			m_info->Release_Ref();
	}

	RefCountedThing *m_info;
};

inline bool operator!=(const AudioEventInfoRef &a, const Rva00087750Ref &b)
{
	return a.m_info != b.m_info;
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AudioEventRTS.h
class AudioEventRTS
{
public:
	virtual ~AudioEventRTS();

	AsciiString m_filenameToLoad;			// +0x04
	AudioEventInfoRef m_eventInfo;			// +0x08
	int m_playingHandle;				// +0x0C
	int m_killThisHandle;				// +0x10
	AsciiString m_eventName;			// +0x14
};

extern AudioEventRTS BfmeTheEmptyAudioEvent;

struct Rva005A00B0AudioClient
{
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C(void *handle);
	virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
	virtual void slot60(); virtual void slot64(); virtual void slot68(); virtual void slot6C();
	virtual void slot70(); virtual void slot74(); virtual void slot78(); virtual void slot7C();
	virtual void slot80(); virtual void slot84(); virtual void slot88(); virtual void slot8C();
	virtual void slot90(); virtual void slot94(); virtual void slot98(); virtual void slot9C();
	virtual void slotA0(); virtual void slotA4(); virtual void slotA8();
	virtual void slotAC(const AudioEventRTS *event) const;	// fills m_eventInfo
};


class AudioManager;
extern AudioManager *TheAudio;
struct Rva0041ABE0Slot { char m_beforeInfo[0x0C]; Rva00087750Ref m_eventInfo; void *m_handle; };
class Rva0041ABE0Owner {
public:
 void rva0041abe0();
 char m_beforeRef[0x10C];
 Rva000B5FD0Ref m_ref;
 char m_beforeSlots[0x144 - 0x110];
 Rva0041ABE0Slot *m_slot144;
 Rva0041ABE0Slot *m_slot148;
};
void Rva0041ABE0Owner::rva0041abe0()
{
 if (m_slot144) { void *handle = m_slot144->m_handle; ((Rva005A00B0AudioClient *)TheAudio)->slot4C(handle); }
 if (m_slot148) { void *handle = m_slot148->m_handle; ((Rva005A00B0AudioClient *)TheAudio)->slot4C(handle); }
 m_ref.clear();
 m_ref = Rva00415C20();
}

// Drawable method at retail 0x00417430, 351 bytes: the audio-event info of the
// drawable's first ambient sound for a body damage state.
//
// Drawable::startAmbientSound (0x00417710) feeds its +0x144 sound slot from it.
// The body is the selection Zero Hour's Drawable::startAmbientSound spells out:
// a customized sound wins unless the state is rubble (and the shared marker set
// by 0x0041ABE0 means "no sound"), then the sound of the damage state, then the
// pristine one for a damaged state. It lives here because it calls the singleton
// helper through the private EDI convention. The method's own name is not
// recovered, so it stays address-derived.

// The ledger's owner of the per-unit sound lookup at 0x00416F20. The body reads
// a template override at +0x04 and a module list at +0x150, both of which the
// Drawable receiver passed here has.
class ThingTemplate
{
public:
	void *getPerUnitFx(int index) const;		// ILT 0x0000286A
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Drawable.h
class Drawable
{
public:
	AudioEventInfoRef rva00417430AmbientInfo(BodyDamageType dt);	// ILT 0x0001B77F
	AudioEventInfoRef rva004175F0AmbientInfo(BodyDamageType dt);	// ILT 0x000089FE
	void rva00417AE0(BodyDamageType newState);

protected:
	void startAmbientSound(BodyDamageType dt, bool onlyIfPermanent);	// ILT 0x0002CB79

private:
	const AudioEventRTS *getPerUnitSound(int index) const
	{
		const AudioEventRTS *sound = (const AudioEventRTS *)reinterpret_cast<const ThingTemplate *>(this)->getPerUnitFx(index);
		if (sound)
			return sound;
		return &BfmeTheEmptyAudioEvent;
	}

	const AudioEventRTS *getAlternateSoundByDamage(BodyDamageType dt) const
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

	const AudioEventRTS *getPerUnitSoundByDamage(BodyDamageType dt) const
	{
		switch (dt)
		{
			case BODY_DAMAGED:
				return getPerUnitSound(0x58);
			case BODY_REALLYDAMAGED:
				return getPerUnitSound(0x59);
			case BODY_RUBBLE:
				return getPerUnitSound(0x5a);
			default:
				return getPerUnitSound(0x57);
		}
	}

	bool isActive() const { return m_unreconstructed_140 && m_unreconstructed_141 && m_unreconstructed_143; }

	unsigned char m_beforeRef[0x10c];
	Rva000B5FD0Ref m_customSoundAmbientInfo;	// +0x10C
	unsigned char m_unreconstructed_110[0x140 - 0x110];
	bool m_unreconstructed_140;
	bool m_unreconstructed_141;
	bool m_unreconstructed_142;
	bool m_unreconstructed_143;
	Rva0041ABE0Slot *m_ambientSound;		// +0x144
	Rva0041ABE0Slot *m_ambientSoundAlternate;	// +0x148
};

// ?rva00417430AmbientInfo@Drawable@@QAE?AVAudioEventInfoRef@@W4BodyDamageType@@@Z
AudioEventInfoRef Drawable::rva00417430AmbientInfo(BodyDamageType dt)
{
	if (dt != BODY_RUBBLE && m_customSoundAmbientInfo.m_ptr)
	{
		if (m_customSoundAmbientInfo != Rva00415C20())
			return AudioEventInfoRef(m_customSoundAmbientInfo.m_ptr);
	}
	else
	{
		const AudioEventRTS *sound = getPerUnitSoundByDamage(dt);
		if (!sound->m_eventName.isEmpty())
		{
			if (!sound->m_eventInfo.m_info)
				((Rva005A00B0AudioClient *)TheAudio)->slotAC(sound);
			return AudioEventInfoRef(sound->m_eventInfo.m_info);
		}
		else if (dt != BODY_PRISTINE && dt != BODY_RUBBLE)
		{
			const AudioEventRTS *pristineSound = getPerUnitSound(0x57);
			if (pristineSound->m_eventName.isNotEmpty())
			{
				if (!pristineSound->m_eventInfo.m_info)
					((Rva005A00B0AudioClient *)TheAudio)->slotAC(pristineSound);
				return pristineSound->m_eventInfo;
			}
		}
	}
	return AudioEventInfoRef();
}

// Drawable method at retail 0x004175F0, 231 bytes: the same for the drawable's
// second ambient sound (slot +0x148, sounds 0x5B..0x5E), without a customized one.
//
// ?rva004175F0AmbientInfo@Drawable@@QAE?AVAudioEventInfoRef@@W4BodyDamageType@@@Z
AudioEventInfoRef Drawable::rva004175F0AmbientInfo(BodyDamageType dt)
{
	const AudioEventRTS *sound = getAlternateSoundByDamage(dt);
	if (!sound->m_eventName.isEmpty())
	{
		if (!sound->m_eventInfo.m_info)
			((Rva005A00B0AudioClient *)TheAudio)->slotAC(sound);
		return sound->m_eventInfo;
	}

	if (dt != BODY_PRISTINE && dt != BODY_RUBBLE)
	{
		const AudioEventRTS *pristineSound = getPerUnitSound(0x5b);
		if (pristineSound->m_eventName.isNotEmpty())
		{
			if (!pristineSound->m_eventInfo.m_info)
				((Rva005A00B0AudioClient *)TheAudio)->slotAC(pristineSound);
			return pristineSound->m_eventInfo;
		}
	}
	return AudioEventInfoRef();
}

// ??4Rva00087750Ref@@QAEAAV0@ABV0@@Z
inline __declspec(noinline) Rva00087750Ref &Rva00087750Ref::operator=(const Rva00087750Ref &other)
{
	if (this != &other)
	{
		if (other.m_info)
			other.m_info->Add_Ref();
		if (m_info)
			m_info->Release_Ref();
		m_info = other.m_info;
	}
	return *this;
}

// Drawable method at retail 0x00417AE0, 366 bytes: restarts the ambient sounds
// when the new damage state has other sounds than the ones that are playing.
//
// It lives here because VC7.1 only keeps retail's registers when it sees the
// bodies of both getters and of the assignment operator. Its caller is
// 0x001CD6B0; the method's own name is not recovered.
//
// ?rva00417AE0@Drawable@@QAEXW4BodyDamageType@@@Z
void Drawable::rva00417AE0(BodyDamageType newState)
{
	if (!isActive())
		return;

	bool changed = false;
	AudioEventInfoRef info = rva00417430AmbientInfo(newState);
	Rva00087750Ref playing;
	if (m_ambientSound != 0)
		playing = m_ambientSound->m_eventInfo;
	if (info != playing)
		changed = true;

	AudioEventInfoRef alternateInfo = rva004175F0AmbientInfo(newState);
	Rva00087750Ref playingAlternate;
	if (m_ambientSoundAlternate != 0)
		playingAlternate = m_ambientSoundAlternate->m_eventInfo;
	if (alternateInfo != playingAlternate)
		changed = true;

	if (changed)
		startAmbientSound(newState, false);
}
