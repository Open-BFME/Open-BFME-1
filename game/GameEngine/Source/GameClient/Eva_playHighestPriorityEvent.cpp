// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Include
// stlport
//
// Eva's priority worker, retail RVA 0x004237E0 (719 bytes). The matched
// Eva::update (0x00423B70, EvaUpdate.cpp) calls it through ILT 0x0000F32B when
// nothing is speaking. It takes the pending event with the highest priority, the
// oldest first, re-arms its status, looks up the sound of the local player's side
// and plays it; if the audio manager returns no real handle it looks again.
//
// The BFME 2 body at 0x001DDF04 (called from its Eva::update as well) is the same
// loop with a living-world branch added. The method's real name is not proven, and
// the thunk table contradicts processPlayingMessages, so it keeps its address.
// Offsets of all records come from the retail body.

#define _STLP_NO_EXCEPTIONS 1
#include <map>
#include <vector>
#include <string.h>
// Compare iterators of either constness in place, without a temporary.
namespace _STL
{
template <class T, class L, class R>
static inline bool operator!=(const _Rb_tree_iterator<T, L> &a, const _Rb_tree_iterator<T, R> &b)
{
	return a._M_node != b._M_node;
}
}
#include "ascii_string.h"
#include "Common/ScalarTypes.h"

extern "C" __declspec(dllimport) int __cdecl _memicmp(const void *a, const void *b, unsigned int count);

struct Coord3D;

class AudioEventInfo
{
public:
	char m_lead[0x38];
	UnsignedInt m_type;		///< +0x38, bit 1: a positional sound
	char m_gap3C[0x84 - 0x3C];
	Int m_kind;			///< +0x84
};

// Counted reference to an audio event info; only its pointer is read here.
class AudioEventRef
{
public:
	~AudioEventRef();
	AudioEventInfo *m_info;
};

class AudioEventRTS
{
public:
	AudioEventRTS(const AsciiString &eventName, Int owner);
	~AudioEventRTS();
	void setPlayerIndex(Int playerIndex);
	void setPosition(const Coord3D *position);

private:
	char m_storage[0x70];
};

class AudioManager
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
	virtual void slot40();
	virtual UnsignedInt addAudioEvent(const AudioEventRTS *event);
};
extern AudioManager *TheAudio;

class Player
{
public:
	Int getPlayerIndex() const { return m_playerIndex; }

	char m_lead[0x24];
	Int m_playerIndex;		///< +0x24
	AsciiString m_side;		///< +0x28
};

class PlayerList
{
public:
	Player *getLocalPlayer() const { return m_local; }

private:
	char m_lead[0x0C];
	Player *m_local;		///< +0x0C
};
extern PlayerList *ThePlayerList;

typedef _STL::map<AsciiString, AudioEventRef> EvaSideSoundMap;

struct EvaCheckInfo
{
	UnsignedInt m_minBlockTime;	///< +0x00, with +0x08: the larger one blocks the event
	UnsignedInt m_expireTime;	///< +0x04
	UnsignedInt m_blockTime;	///< +0x08
	UnsignedInt m_priority;		///< +0x0C
	EvaSideSoundMap m_sideSounds;	///< +0x10
};

// The matched helper at 0x00423300 picks the play position of a status record; it
// is reached by its ledger spelling.
class BfmeThingYQ;
class Vector3YQ;
class Gen_00423300
{
public:
	Vector3YQ *bfmeAnchorYQ(BfmeThingYQ *player);
};

class EvaCheck
{
public:
	Real getAge(const EvaCheckInfo &info) const { return (Real)info.m_expireTime - m_aboutToPlayTime; }
	void markPlayed(const EvaCheckInfo *info)
	{
		m_aboutToPlayTime = -1.0f;
		m_blockedTime = (Real)_STL::max(info->m_minBlockTime, info->m_blockTime);
	}
	const Coord3D *getPlayPosition(Player *player)
	{
		return (const Coord3D *)((Gen_00423300 *)this)->bfmeAnchorYQ((BfmeThingYQ *)player);
	}

	Real m_blockedTime;		///< +0x00
	Real m_aboutToPlayTime;		///< +0x04, negative when nothing is pending
	char m_rest[0x10];
};

// Retail inlines this length-limited comparison of the two names.
static inline Int compareSideNoCase(const AsciiString &side, const AsciiString &key)
{
	Int keyLength = ((const StringBase<char> &)key).getLength();
	const char *keyText = key.str();
	Int sideLength = ((const StringBase<char> &)side).getLength();
	const char *sideText = side.str();
	Int result = _memicmp(sideText, keyText, sideLength < keyLength ? sideLength : keyLength);
	if (result != 0)
		return result;
	return sideLength - keyLength;
}

class Eva
{
public:
	void rva004237E0PlayHighestPriorityEvent();

private:
	char m_lead[0x0C];
	_STL::vector<EvaCheckInfo> m_checkInfos;	///< +0x0C
	char m_gap18[0x4C - 0x18];
	_STL::vector<EvaCheck> m_checks;		///< +0x4C
	UnsignedInt m_speechHandle;			///< +0x58
};

void Eva::rva004237E0PlayHighestPriorityEvent()
{
	Bool keepLooking;
	do
	{
		keepLooking = false;
		Int bestIndex = -1;
		UnsignedInt bestPriority = 0;
		Real bestTime = 0.0f;
		for (UnsignedInt i = 0; i < m_checkInfos.size(); ++i)
		{
			EvaCheck &check = m_checks[i];
			if (check.m_aboutToPlayTime >= 0.0f)
			{
				const EvaCheckInfo &info = m_checkInfos[i];
				UnsignedInt priority = info.m_priority;
				Real time = check.getAge(info);
				if (bestIndex == -1 || priority > bestPriority || (priority == bestPriority && time < bestTime))
				{
					bestIndex = i;
					bestPriority = priority;
					bestTime = time;
				}
			}
		}

		// Nothing is waiting to play.
		if (bestIndex == -1)
			return;

		EvaCheckInfo &info = m_checkInfos[bestIndex];
		EvaCheck &check = m_checks[bestIndex];
		check.markPlayed(&info);

		keepLooking = true;
		Player *localPlayer = ThePlayerList->getLocalPlayer();
		if (localPlayer == 0)
			return;

		AsciiString side = localPlayer->m_side;
		EvaSideSoundMap::iterator it = info.m_sideSounds.begin();
		EvaSideSoundMap::iterator end = info.m_sideSounds.end();
		for (; it != end; ++it)
		{
			if (compareSideNoCase(side, (*it).first) == 0)
				break;
		}
		if (it != end)
		{
			const AudioEventRef &sound = (*it).second;
			if (sound.m_info != 0)
			{
				// The constructor's recorded name takes the reference as a string handle.
				AudioEventRTS speech(*(const AsciiString *)&sound, 0);
				speech.setPlayerIndex(localPlayer->getPlayerIndex());
				const AudioEventInfo *event = sound.m_info;
				if (event->m_kind == 3 || (event->m_kind == 2 && (event->m_type & 2)))
					speech.setPosition(check.getPlayPosition(localPlayer));
				m_speechHandle = TheAudio->addAudioEvent(&speech);
				if (m_speechHandle >= 5)
					keepLooking = false;
			}
		}
	} while (keepLooking);
}
