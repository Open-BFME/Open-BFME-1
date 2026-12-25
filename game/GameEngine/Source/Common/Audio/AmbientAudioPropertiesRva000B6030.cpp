// stlport
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Igame/Libraries/Source/WWVegas/WWLib

#include "Common/DynamicAudioEventInfo.h"
#include "Common/Dict.h"

template <> inline bool StringBase<char>::isEmpty() const { return m_data == 0 || m_data->length == 0; }

extern const StaticNameKey TheKey_objectSoundAmbient;
extern const StaticNameKey TheKey_objectSoundAmbientCustomized;
extern const StaticNameKey TheKey_objectSoundAmbientEnabled;
extern const StaticNameKey TheKey_objectSoundAmbientLooping;
extern const StaticNameKey TheKey_objectSoundAmbientMinVolume;
extern const StaticNameKey TheKey_objectSoundAmbientVolume;
extern const StaticNameKey TheKey_objectSoundAmbientMinRange;
extern const StaticNameKey TheKey_objectSoundAmbientMaxRange;
extern const StaticNameKey TheKey_objectSoundAmbientPriority;

// Reference-counted base of the audio description: vtable, then the count.
class RefCountedThing
{
public:
	virtual ~RefCountedThing();

	void Release_Ref()
	{
		if (InterlockedDecrement(&m_refCount) <= 0)
			delete this;
	}

	long m_refCount;
};

// The audio description. BFME's object is 0xA4 bytes with the override flags;
// the vendor class has a different layout, so its fields are not used here.
class Rva0041D290AudioInfo : public RefCountedThing
{
public:
	Rva0041D290AudioInfo(const Rva0041D290AudioInfo &baseInfo, Int extra);

	Bool isPermanentSound() const { return rva000874E0(); }

	void overrideLoopFlag(Bool value) { dynamicInfo()->overrideLoopFlag(value); }
	void overrideVolume(Real value) { dynamicInfo()->overrideVolume(value); }
	void overrideMinVolume(Real value) { dynamicInfo()->overrideMinVolume(value); }
	void overrideMinRange(Real value) { dynamicInfo()->overrideMinRange(value); }
	void overrideMaxRange(Real value) { dynamicInfo()->overrideMaxRange(value); }
	void overridePriority(AudioPriority value) { dynamicInfo()->overridePriority(value); }

private:
	Bool rva000874E0() const;

	DynamicAudioEventInfo *dynamicInfo() { return reinterpret_cast<DynamicAudioEventInfo *>(this); }

	char m_body[0xA4 - 8];
};

// Shared reference to a description. Both bodies must be visible here: the
// parser's register use depends on them.
class Rva000B97D0Ptr
{
public:
	Rva000B97D0Ptr() : m_ptr(0) {}

	__declspec(noinline) ~Rva000B97D0Ptr()
	{
		if (m_ptr)
			m_ptr->Release_Ref();
	}

	__declspec(noinline) Rva000B97D0Ptr &operator=(const Rva000B97D0Ptr &other)
	{
		if (this != &other)
		{
			if (other.m_ptr)
				InterlockedIncrement(&other.m_ptr->m_refCount);
			if (m_ptr)
				m_ptr->Release_Ref();
			m_ptr = other.m_ptr;
		}
		return *this;
	}

	Rva0041D290AudioInfo *m_ptr;
};

// The caller's output slot: released inline on entry, assigned out of line.
class Rva000B5FD0Ref
{
public:
	void release()
	{
		if (m_ptr)
		{
			m_ptr->Release_Ref();
			m_ptr = 0;
		}
	}

	void assign(RefCountedThing *info);

	Rva0041D290AudioInfo *m_ptr;
};

class Rva000B6030Event
{
public:
	virtual ~Rva000B6030Event();
	void *m_filenameToLoad;
	Rva000B97D0Ptr m_eventInfo;		///< +0x08
};

class Rva00416FA0Receiver
{
public:
	const Rva000B6030Event *getSound(Int index) const;
};

class Rva00087BD0
{
public:
	void *get(int i);
};

class Rva000B6030AudioManager
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03(); virtual void slot04();
	virtual void slot05(); virtual void slot06(); virtual void slot07(); virtual void slot08(); virtual void slot09();
	virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13(); virtual void slot14();
	virtual void slot15(); virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23(); virtual void slot24();
	virtual void slot25(); virtual void slot26(); virtual void slot27(); virtual void slot28(); virtual void slot29();
	virtual void slot30(); virtual void slot31(); virtual void slot32(); virtual void slot33(); virtual void slot34();
	virtual void slot35(); virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
	virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43(); virtual void slot44();
	virtual void slot45(); virtual void slot46(); virtual void slot47(); virtual void slot48(); virtual void slot49();
	virtual void slot50(); virtual void slot51(); virtual void slot52(); virtual void slot53(); virtual void slot54();
	virtual void slot55(); virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
	virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63(); virtual void slot64();
	virtual void slot65(); virtual void slot66(); virtual void slot67(); virtual void slot68(); virtual void slot69();
	virtual Rva000B97D0Ptr findRva000B6030Info(const AsciiString &eventName) const;
};

class AudioManager;
extern AudioManager *TheAudio;

enum { AMBIENT_SOUND = 0x57 };

// Reads a map object's ambient sound settings: which sound to play, whether it
// is forced off, any per-object overrides, and whether it starts enabled. The
// sound falls back to the drawable's own ambient sound, then the template's.
void __cdecl parseAmbientAudioProperties_000B6030(Dict *properties, const Rva00416FA0Receiver *drawableReceiver,
	Rva00087BD0 *templateReceiver, Bool *forceOff, Rva000B5FD0Ref *audioToModify, Bool *soundEnabled)
{
	*forceOff = false;
	audioToModify->release();
	*soundEnabled = false;

	if (TheAudio == 0 || properties == 0)
		return;

	Bool soundEnabledExists;
	*soundEnabled = properties->getBool(TheKey_objectSoundAmbientEnabled.key(), &soundEnabledExists);

	Bool exists;
	AsciiString valStr = properties->getAsciiString(TheKey_objectSoundAmbient.key(), &exists);
	if (exists)
	{
		if (valStr.isEmpty())
		{
			*forceOff = true;
			*soundEnabled = false;
			return;
		}

		Rva000B97D0Ptr baseInfo = reinterpret_cast<Rva000B6030AudioManager *>(TheAudio)->findRva000B6030Info(valStr);
		if (baseInfo.m_ptr != 0)
			audioToModify->assign(new Rva0041D290AudioInfo(*baseInfo.m_ptr, 0));
	}

	if (!*forceOff)
	{
		Bool valBool = properties->getBool(TheKey_objectSoundAmbientCustomized.key(), &exists);
		if (exists && valBool)
		{
			if (audioToModify->m_ptr == 0)
			{
				Rva000B97D0Ptr baseInfo;
				if (drawableReceiver == 0 && templateReceiver == 0)
					return;
				const Rva000B6030Event *sound = drawableReceiver ? drawableReceiver->getSound(AMBIENT_SOUND) : static_cast<const Rva000B6030Event *>(templateReceiver->get(AMBIENT_SOUND));
				if (sound)
				{
					baseInfo = sound->m_eventInfo;
					if (baseInfo.m_ptr != 0)
						audioToModify->assign(new Rva0041D290AudioInfo(*baseInfo.m_ptr, 0));
				}
			}

			if (audioToModify->m_ptr != 0)
			{
				valBool = properties->getBool(TheKey_objectSoundAmbientLooping.key(), &exists);
				if (exists)
					audioToModify->m_ptr->overrideLoopFlag(valBool);

				Real valReal = properties->getReal(TheKey_objectSoundAmbientMinVolume.key(), &exists);
				if (exists)
					audioToModify->m_ptr->overrideMinVolume(valReal);

				valReal = properties->getReal(TheKey_objectSoundAmbientVolume.key(), &exists);
				if (exists)
					audioToModify->m_ptr->overrideVolume(valReal);

				valReal = properties->getReal(TheKey_objectSoundAmbientMinRange.key(), &exists);
				if (exists)
					audioToModify->m_ptr->overrideMinRange(valReal);

				valReal = properties->getReal(TheKey_objectSoundAmbientMaxRange.key(), &exists);
				if (exists)
					audioToModify->m_ptr->overrideMaxRange(valReal);

				Int valInt = properties->getInt(TheKey_objectSoundAmbientPriority.key(), &exists);
				if (exists)
					audioToModify->m_ptr->overridePriority((AudioPriority)valInt);
			}
		}
	}

	if (!soundEnabledExists)
	{
		if (audioToModify->m_ptr != 0)
		{
			*soundEnabled = audioToModify->m_ptr->isPermanentSound();
		}
		else
		{
			Rva000B97D0Ptr baseInfo;
			const Rva000B6030Event *sound = 0;
			if (drawableReceiver || templateReceiver)
				sound = drawableReceiver ? drawableReceiver->getSound(AMBIENT_SOUND)
					: static_cast<const Rva000B6030Event *>(templateReceiver->get(AMBIENT_SOUND));
			if (sound)
				baseInfo = sound->m_eventInfo;

			if (baseInfo.m_ptr != 0)
				*soundEnabled = baseInfo.m_ptr->isPermanentSound();
			else
				*soundEnabled = true;
		}
	}
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?rva000874E0@Rva0041D290AudioInfo@@ABE_NXZ=?bfmeReady@Gen_000874E0@@QBEHXZ")
#pragma comment(linker, "/alternatename:?getSound@Rva00416FA0Receiver@@QBEPBVRva000B6030Event@@H@Z=?getSound@ThingTemplate@@QBEPBVAudioEventRTS@@H@Z")
#pragma comment(linker, "/alternatename:??0Rva0041D290AudioInfo@@QAE@ABV0@H@Z=?bfmeInitCJA@BfmeThingCJA@@QAEPAU1@PAX0@Z")
