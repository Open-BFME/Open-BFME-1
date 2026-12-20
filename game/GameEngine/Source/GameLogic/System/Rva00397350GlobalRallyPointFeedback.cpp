// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Rally-point feedback the dispatcher calls with (Object *, const Coord3D &);
// no symbol proves a historical owner, so the name keeps the retail address.

#include "../../../Include/Common/ScalarTypes.h"



#include "../../../../Libraries/Include/Lib/Coord3D.h"

#include "ascii_string.h"

// unicode_string.h declares the default ctor out of line; retail inlines it.
#include "../../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"
inline UnicodeString::UnicodeString(const UnicodeString &that) { ((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&that); }
inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }


class Drawable;
class Player;

class Object
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual Drawable *getDrawable();

	Bool isLocallyControlled() const;
	Player *getControllingPlayer() const;
};

typedef void (__cdecl *ObjectIterateFunc)(Object *, void *);

class Player
{
public:
	void iterateObjects(ObjectIterateFunc routine, void *state) const;

	unsigned char m_unmodelled[0x24];
	Int m_playerIndex;

	Int getPlayerIndex() const { return m_playerIndex; }
};

class Drawable
{
public:
	unsigned char m_unmodelled[0x3AC];
	Bool m_selected;

	Bool isSelected() const { return m_selected; }
};

class GameTextInterface
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual UnicodeString fetch(const char *label, Bool *exists = 0);
};

class InGameUI
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void message(UnicodeString format, ...);
};

#include "../../../Include/Common/ObjectID.h"




class AudioEventRTS
{
public:
	// Retail's static initializer calls ILT 0x00025306 -> 0x000B2CC0, the
	// (const AsciiString&, Int) constructor; the ObjectID overload is 0x000B4350.
	AudioEventRTS(const AsciiString &eventName, Int extra = 0);
	virtual void slot00();
	~AudioEventRTS();
	void setPosition(const Coord3D *position);
	void setPlayerIndex(Int playerIndex);

private:
	unsigned char m_unmodelled[0x6C];
};

class AudioClient
{
public:
#define AUDIO_SLOT(n) virtual void audioSlot##n();
	AUDIO_SLOT(00) AUDIO_SLOT(04) AUDIO_SLOT(08) AUDIO_SLOT(0C)
	AUDIO_SLOT(10) AUDIO_SLOT(14) AUDIO_SLOT(18) AUDIO_SLOT(1C)
	AUDIO_SLOT(20) AUDIO_SLOT(24) AUDIO_SLOT(28) AUDIO_SLOT(2C)
	AUDIO_SLOT(30) AUDIO_SLOT(34) AUDIO_SLOT(38) AUDIO_SLOT(3C)
	AUDIO_SLOT(40)
	virtual void addAudioEvent(AudioEventRTS *event);
#undef AUDIO_SLOT
};

class ControlBar
{
public:
	unsigned char m_unmodelled[0x24];
	Bool m_uiDirty;

	// ControlBar::markUIDirty is a rowed body in ControlBar.cpp; this private
	// view only needs the same store inlined, so it carries a TU-unique
	// spelling (identical instructions, no second COMDAT under retail's name).
	void markUIDirtyLocal() { m_uiDirty = true; }
};

struct BfmeReferenceOwner;
struct BfmeReferenceResolveState;

extern Int bfmeResolveReferenceIfEnabled(
	BfmeReferenceOwner *owner, BfmeReferenceResolveState *state);

// Position copied from the caller plus the resolved count at +0x0c, which the
// landed callback bfmeResolveReferenceIfEnabled increments.
struct Rva00397350ResolveState
{
	Coord3D m_position;
	Int m_resolvedCount;
};

extern GameTextInterface *TheGameText;
extern InGameUI *TheInGameUI;
class AudioManager;
extern AudioManager *TheAudio;
#define TheAudioClientUpdate ((AudioClient *)TheAudio)
extern ControlBar *TheControlBar;

void Rva00397350GlobalRallyPointFeedback(
	Object *object, const Coord3D &position)
{
	Bool isLocal = object->isLocallyControlled();
	Rva00397350ResolveState state;
	state.m_position.x = position.x;
	state.m_position.y = position.y;
	state.m_position.z = position.z;
	state.m_resolvedCount = 0;

	object->getControllingPlayer()->iterateObjects(
		(ObjectIterateFunc)bfmeResolveReferenceIfEnabled,
		(void *)&state);

	if (isLocal && state.m_resolvedCount > 0)
	{
		UnicodeString message;
		message.format(TheGameText->fetch("GUI:GlobalRallyPointSet"));
		TheInGameUI->message(message);

		static AudioEventRTS rallyPointSet("RallyPointSet");
		rallyPointSet.setPosition(&position);
		rallyPointSet.setPlayerIndex(object->getControllingPlayer()->getPlayerIndex());
		TheAudioClientUpdate->addAudioEvent(&rallyPointSet);

		Drawable *drawable = object->getDrawable();
		if (drawable && drawable->isSelected())
			TheControlBar->markUIDirtyLocal();
	}
}
