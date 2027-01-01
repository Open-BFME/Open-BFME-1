// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

// Open-BFME5: thin AudioEventRTS constructors that call outlined initFromName
// (ILT 0x0004A86D) after the member zeros.
//   extra       0x000B2D90 101B  (counted reference)
//   positional  0x000B2F00 133B  (counted reference)
//   ObjectID    0x000B4440 141B  (ReferencePtr<const AudioEventInfo>)
//   DrawableID  0x000B45E0 141B  (ReferencePtr<const AudioEventInfo>)
//   LivingWorld 0x000B4780 145B  (counted reference)

#include "ascii_string.h"

// One-word ABI view shared with the ObjectID overload. The legacy
// initFromName declaration uses AsciiString for this word. At RVA 0x000B2610
// the helper reads the name at info+8 and binds the counted reference.
struct AudioEventInfoRef { void *ptr; };

// Retail's thunk table confirms this type for the ObjectID and DrawableID overloads. It fits neither
// the class above nor this one for the other three, so more than this type is open there.
#include "../../../../Libraries/Source/templates/templates_referenceptr.h"
class AudioEventInfo;

#include "../../../Include/Common/ObjectID.h"




#include "../../../Include/Common/DrawableID.h"




#include "../../../Include/Common/Enums/LivingWorldID.h"




class CountedPtr
{
public:
	CountedPtr() : m_ptr(0) {}
	~CountedPtr();

	void *m_ptr;
};

struct Coord3D
{
	unsigned int x, y, z;
};

class AudioEventRTS
{
public:
	AudioEventRTS(const AudioEventInfoRef &eventInfo, int extra);
	AudioEventRTS(const AudioEventInfoRef &eventInfo, const Coord3D *positionOfAudio, int extra);
	AudioEventRTS(const ReferencePtr<const AudioEventInfo> &eventInfo, ObjectID ownerID);
	AudioEventRTS(const ReferencePtr<const AudioEventInfo> &eventInfo, DrawableID drawableID);
	AudioEventRTS(const AudioEventInfoRef &eventInfo, LivingWorldID ownerID);
	virtual ~AudioEventRTS();
	void initFromName(const AsciiString &eventName);
	void resolveOwnerPosition(Coord3D *pos, bool *found);

private:
	AsciiString m_filenameToLoad;
	CountedPtr m_eventInfo;
	unsigned int m_playingHandle;
	unsigned int m_killThisHandle;
	AsciiString m_eventName;
	AsciiString m_attackName;
	AsciiString m_decayName;
	char m_20[8];
	unsigned int m_timeOfDay;
	unsigned int m_objectID;
	int m_ownerType;
	Coord3D m_position;
	unsigned char m_flag40;
	char m_41[0x6C - 0x41];
	AsciiString m_tail;
};

// object-symbol=??0AudioEventRTS@@QAE@ABUAudioEventInfoRef@@H@Z
AudioEventRTS::AudioEventRTS(const AudioEventInfoRef &eventInfo, int extra)
{
	initFromName(reinterpret_cast<const AsciiString &>(eventInfo));
	m_timeOfDay = static_cast<unsigned int>(extra);
}

// object-symbol=??0AudioEventRTS@@QAE@ABUAudioEventInfoRef@@PBUCoord3D@@H@Z
AudioEventRTS::AudioEventRTS(const AudioEventInfoRef &eventInfo, const Coord3D *positionOfAudio, int extra)
{
	initFromName(reinterpret_cast<const AsciiString &>(eventInfo));
	m_position = *positionOfAudio;
	m_ownerType = 0;
	m_timeOfDay = static_cast<unsigned int>(extra);
	m_flag40 = 1;
}

AudioEventRTS::AudioEventRTS(const ReferencePtr<const AudioEventInfo> &eventInfo, ObjectID ownerID)
{
    // Keep the established helper's source-local spelling and pin. Its argument
    // is the same one-pointer ref ABI; the helper dereferences it as info+8.
    initFromName(reinterpret_cast<const AsciiString &>(eventInfo));
	m_objectID = ownerID;
	m_timeOfDay = 0;
	if (ownerID)
		m_ownerType = 2;
	else
		m_objectID = INVALID_ID;

	Coord3D pos;
	resolveOwnerPosition(&pos, reinterpret_cast<bool *>(
		reinterpret_cast<char *>(&pos) + 0x1C));
}

AudioEventRTS::AudioEventRTS(const ReferencePtr<const AudioEventInfo> &eventInfo, DrawableID drawableID)
{
	initFromName(reinterpret_cast<const AsciiString &>(eventInfo));
	m_objectID = static_cast<unsigned int>(drawableID);
	m_timeOfDay = 0;
	if (drawableID)
		m_ownerType = 1;
	else
		m_objectID = INVALID_ID;

	Coord3D pos;
	resolveOwnerPosition(&pos, reinterpret_cast<bool *>(
		reinterpret_cast<char *>(&pos) + 0x1C));
}

// object-symbol=??0AudioEventRTS@@QAE@ABUAudioEventInfoRef@@W4LivingWorldID@@@Z
AudioEventRTS::AudioEventRTS(const AudioEventInfoRef &eventInfo, LivingWorldID ownerID)
{
	initFromName(reinterpret_cast<const AsciiString &>(eventInfo));
	m_objectID = static_cast<unsigned int>(ownerID);
	m_timeOfDay = 1;
	if (ownerID)
		m_ownerType = 5;
	else
		m_objectID = INVALID_ID;

	Coord3D pos;
	resolveOwnerPosition(&pos, reinterpret_cast<bool *>(
		reinterpret_cast<char *>(&pos) + 0x1C));
}
