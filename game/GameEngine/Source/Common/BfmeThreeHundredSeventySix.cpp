// cl: /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include/Precompiled
#include "game_type.h"

struct BfmeClockYD
{
	unsigned char m_bfmeHead[0x3c];
	int m_bfmeNow;
};

class GameLogic;

// The retail global at 0x012F0898 is EA's GameLogic *TheGameLogic; this TU
// reads it through a local view holding only the frame stamp.
extern GameLogic *TheGameLogic;

#include "../../../Libraries/Source/templates/templates_referenceptr.h"
class AudioEventInfo;

class AudioEventRTS
{
public:
	AudioEventRTS(const ReferencePtr<const AudioEventInfo> &eventInfo, ObjectID ownerID);
	~AudioEventRTS();
	unsigned char m_bfmeTail[0x70];
};

// Retail's global at 0x012ED668 is EA's `AudioManager *TheAudio`, defined once in
// Common/Audio/GameAudio.cpp.  This TU only reaches the object through the
// +0x44 addAudioEvent vslot, so the local view keeps just that dispatch shape;
// the global itself carries the canonical type so the linked build has one name.
class AudioManager
{
public:
	virtual void bfmeUnused00();
	virtual void bfmeUnused01();
	virtual void bfmeUnused02();
	virtual void bfmeUnused03();
	virtual void bfmeUnused04();
	virtual void bfmeUnused05();
	virtual void bfmeUnused06();
	virtual void bfmeUnused07();
	virtual void bfmeUnused08();
	virtual void bfmeUnused09();
	virtual void bfmeUnused10();
	virtual void bfmeUnused11();
	virtual void bfmeUnused12();
	virtual void bfmeUnused13();
	virtual void bfmeUnused14();
	virtual void bfmeUnused15();
	virtual void bfmeUnused16();
	virtual int addAudioEvent(const AudioEventRTS *event);
};

typedef int (__fastcall *AudioEventCall)(AudioManager *, const AudioEventRTS *, const AudioEventRTS *);

struct AudioManagerVtable
{
	void *m_bfmeSlots[17];
	AudioEventCall addAudioEvent;
};

extern AudioManager *TheAudio;

class GateOpenAndCloseBehavior
{
public:
	void playSound();
};

struct BfmeSoundSetYD
{
	unsigned char m_bfmeHead[0x18];
	ReferencePtr<const AudioEventInfo> m_bfmeEventName;
	unsigned char m_bfmeGap[4];
	ReferencePtr<const AudioEventInfo> m_bfmeEventNameTwo;
};

struct BfmeOwnerYD
{
	unsigned char m_bfmeHead[0x74];
	ObjectID m_bfmeOwnerID;
};

// The step call in bfmeGoYD goes through ILT 0x00048D6A, the ledger's 5-byte
// row ?j_00048d6a@@YAXXZ (game/gen_small/thunks_035.cpp), as tools/callees.py
// 0x1fd5a0 60 prints.  Nothing defines the pinned
// ?bfmeStepYD@BfmeThingYD@@QAEXXZ, so the call names the thunk through a raw
// pointer bridge that keeps the thiscall shape.
void j_00048d6a();

class BfmeThingYD
{
public:
	virtual void bfmeSpareYDa0();
	virtual void bfmeSpareYDa1();
	virtual void bfmeSpareYDa2();
	virtual void bfmeSpareYDa3();
	virtual void bfmeSpareYDa4();
	virtual void bfmeSpareYDa5();
	virtual bool bfmeAskTwoYD();
	virtual void bfmeSpareYDb0();
	virtual void bfmeSpareYDb1();
	virtual void bfmeSpareYDb2();
	virtual bool bfmeAskOneYD();
	void bfmeSetYD(int what);
	void bfmeGoYD();
	unsigned char m_bfmePrefix[4];
	BfmeSoundSetYD *m_bfmeSoundSet;
	BfmeOwnerYD *m_bfmeOwner;
	unsigned char m_bfmeHead[0x18];
	int m_bfmeMode;
	unsigned char m_bfmeGapMode[4];
	bool m_bfmeFlag;
	unsigned char m_bfmeGapOne[3];
	int m_bfmeCount;
	unsigned char m_bfmeGapTwo[4];
	int m_bfmeStamp;
	unsigned char m_bfmeGapThree[4];
	int m_bfmeAudioHandle;
	bool m_bfmePlaying;
};

void BfmeThingYD::bfmeSetYD(int what)
{
	if (m_bfmeMode == what)
		return;

	BfmeSoundSetYD *soundSet = m_bfmeSoundSet;
	BfmeOwnerYD *owner = m_bfmeOwner;
	switch (what)
	{
	case 0:
		if (soundSet->m_bfmeEventName.m_obj != 0)
		{
			ObjectID ownerID = owner->m_bfmeOwnerID;
			AudioEventRTS event(soundSet->m_bfmeEventName, ownerID);
			AudioManager *audio = TheAudio;
			AudioManagerVtable *vtable = *(AudioManagerVtable **)audio;
			m_bfmeAudioHandle = vtable->addAudioEvent(audio, &event, &event);
		}
		goto setNotPlaying;
	case 2:
		if (soundSet->m_bfmeEventNameTwo.m_obj != 0)
		{
			ObjectID ownerID = owner->m_bfmeOwnerID;
			AudioEventRTS event(soundSet->m_bfmeEventNameTwo, ownerID);
			AudioManager *audio = TheAudio;
			AudioManagerVtable *vtable = *(AudioManagerVtable **)audio;
			m_bfmeAudioHandle = vtable->addAudioEvent(audio, &event, &event);
		}
	setNotPlaying:
		m_bfmePlaying = false;
		break;
	case 1:
	case 3:
		if (!m_bfmePlaying)
			reinterpret_cast<GateOpenAndCloseBehavior *>(this)->playSound();
		break;
	}

	m_bfmeMode = what;
}

void BfmeThingYD::bfmeGoYD()
{
	if (!bfmeAskOneYD())
		return;
	if (!bfmeAskTwoYD())
		return;
	union
	{
		void (*raw)(void);
		void (BfmeThingYD::*typed)();
	} step;
	step.raw = &j_00048d6a;
	(this->*step.typed)();
	bfmeSetYD(2);
	m_bfmeFlag = false;
	m_bfmeCount = 0;
	m_bfmeStamp = ((BfmeClockYD *)TheGameLogic)->m_bfmeNow;
}
