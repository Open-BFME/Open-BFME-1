// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// ?rva0060F3C0@BfmeLivingWorldManager@@QAEXXZ

// The LivingWorldManager plays a queued Living World audio event, drops the
// queued name, marks LivingWorldLogic as active, and clears its pending flag.

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(
	long volatile *value);

class BfmeStringData
{
public:
	virtual ~BfmeStringData();

	long m_refCount;

	void destroy()
	{
		delete this;
	}

	void Release_Ref()
	{
		long references = InterlockedDecrement(&m_refCount);
		if (references <= 0)
			destroy();
	}
};

class AsciiString;

// The queued name, seen as the string's one data pointer.
class QueuedSoundName
{
public:
	const AsciiString &asString() const
	{
		return *reinterpret_cast<const AsciiString *>(this);
	}

	void clear()
	{
		// Through a reference and a separate destroy(): this gives the string
		// data and its address the registers retail uses.
		BfmeStringData *&data = m_data;
		if (data != 0)
		{
			data->Release_Ref();
			m_data = 0;
		}
	}

	BfmeStringData *m_data;
};

enum LivingWorldID
{
	INVALID_LIVING_WORLD_ID = 0
};

class AudioEventRTS
{
public:
	~AudioEventRTS();

private:
	unsigned char m_padding[0x70];
};

// Retail has two AudioEventRTS constructors with this signature. This name
// selects the thin one at 0x000B4780, which calls initFromName out of line.
class Rva000B4780AudioEvent : public AudioEventRTS
{
public:
	Rva000B4780AudioEvent(const AsciiString &eventName, LivingWorldID ownerID);
};

class ClientSubsystem
{
public:
#define SLOT(n) virtual void slot##n();
	SLOT(00) SLOT(01) SLOT(02) SLOT(03)
	SLOT(04) SLOT(05) SLOT(06) SLOT(07)
	SLOT(08) SLOT(09) SLOT(10) SLOT(11)
	SLOT(12) SLOT(13) SLOT(14) SLOT(15)
	SLOT(16)
	virtual void addAudioEvent(AudioEventRTS *event);
#undef SLOT
};

extern "C" ClientSubsystem *__identifier("?TheAudio@@3PAVAudioManager@@A");
#define TheAudioClientUpdate __identifier("?TheAudio@@3PAVAudioManager@@A")

struct LivingWorldLogicSub
{
	unsigned char m_padding[0x10];
	unsigned char m_active;
};

class CampaignObject
{
public:
	unsigned char m_padding[0x28];
	LivingWorldLogicSub *m_sub;
};

extern "C" CampaignObject *__identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A");
#define TheLivingWorldLogic __identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A")

class BfmeLivingWorldManager
{
public:
	void rva0060F3C0();

private:
	unsigned char m_padding[0x238];
	QueuedSoundName m_soundName;
	LivingWorldID m_soundOwner;
	unsigned char m_padding240[0x54];
	unsigned char m_soundPending;
};

void BfmeLivingWorldManager::rva0060F3C0()
{
	QueuedSoundName &soundName = m_soundName;
	if (m_soundName.m_data)
	{
		Rva000B4780AudioEvent event(soundName.asString(), m_soundOwner);
		ClientSubsystem *audio = TheAudioClientUpdate;
		audio->addAudioEvent(&event);
		soundName.clear();
	}

	TheLivingWorldLogic->m_sub->m_active = 1;
	m_soundPending = 0;
}
