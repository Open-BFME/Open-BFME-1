// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Retail 0x00396D40, the rally-point setter the game reaches through the ILT
// thunk 0x00001479.  The Zero Hour twin is the file-static
// GameLogicDispatch.cpp:doSetRallyPoint and every string this body quotes is
// that function's ("HumanLocomotor", "GUI:RallyPointNoPath",
// "UnableToSetRallyPoint", "GUI:RallyPointSet", "RallyPointSet"), so the
// identity is the twin's.  The four-argument shape and the Bool result are not
// the twin's, so the ledger row carries the corrected signature.
//
// Both retail callers fix the extra arguments.  GameLogic's message dispatcher
// (0x00397540 +0x05EB) pushes (object, &coord, 1, 0) and the resolve callback
// bfmeResolveReferenceIfEnabled (0x003972F0 +0x26) pushes (object, &coord, 0, 0),
// so the third argument is the per-object feedback switch - the global-rally-point
// pass in Rva00397350GlobalRallyPointFeedback.cpp runs with it clear and prints
// one aggregate message instead - and the fourth is an optional object whose
// position replaces the requested one.  Both callers pass zero for the fourth,
// so its class is unproven; only its +0x38 Coord3D is read.
//
// Shape: the named locomotor template and the plain str() chain are what give
// retail's register roles (object in EDI).

typedef int Int;
typedef bool Bool;
typedef float Real;
typedef unsigned short WideChar;

// The pathfinder predicates are pinned with Vector3 spelled as their own first
// argument type; Coord3D derives from it so the conversions cost no code.
class Vector3
{
public:
	Real x;
	Real y;
	Real z;
};

// class-gate: allow Coord3D the thunk order confirms the class key and the pathfinder call takes it as a Vector3; the shared header is a bare struct
class Coord3D : public Vector3
{
};

#include "ascii_string.h"

#include "unicode_string.h"

// Match the inline lifetime operations used by global rally feedback.
inline UnicodeString::UnicodeString() : m_text(0) {}

inline UnicodeString::UnicodeString(const UnicodeString &other)
{
	((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(
		*(const StringBase<unsigned short> *)&other);
}

inline UnicodeString::~UnicodeString()
{
	((StringBase<unsigned short> *)this)->releaseBuffer();
}

class Drawable;
class ExitInterface;
class LocomotorSet;
class LocomotorTemplate;
class Object;
class Pathfinder;
class Player;

enum NameKeyType
{
	NAMEKEY_NONE = 0
};

class BfmeOverridable
{
public:
	BfmeOverridable *friend_getFinalOverride();
};

// The +0x0C string is the object's display name when its drawable has none.
class ThingTemplate
{
public:
	const UnicodeString &getDisplayName() const { return m_displayName; }

	void *m_vtable;
	const ThingTemplate *m_nextOverride;
	unsigned char m_pad08[4];
	UnicodeString m_displayName;
};

// An override-following template reference, the walk BfmeTryResolveReference.cpp
// proves at 0x003972F0.
class ThingTemplateRef
{
public:
	const ThingTemplate *get() const
	{
		if (!m_template)
			return 0;
		if (!m_template->m_nextOverride)
			return m_template;
		return (const ThingTemplate *)((BfmeOverridable *)m_template->m_nextOverride)
			->friend_getFinalOverride();
	}

private:
	const ThingTemplate *m_template;
};

class Object
{
public:
	Bool isLocallyControlled() const;
	ExitInterface *getObjectExitInterface() const;
	Player *getControllingPlayer() const;

	const Coord3D &getPosition() const { return m_position; }

#define OBJECT_SLOT(n) virtual void objectSlot##n();
	OBJECT_SLOT(00) OBJECT_SLOT(04) OBJECT_SLOT(08) OBJECT_SLOT(0C)
	OBJECT_SLOT(10) OBJECT_SLOT(14) OBJECT_SLOT(18) OBJECT_SLOT(1C)
	OBJECT_SLOT(20) OBJECT_SLOT(24)
	virtual Drawable *getDrawable();
#undef OBJECT_SLOT

	const UnicodeString &getDisplayName() const { return m_template.get()->getDisplayName(); }

	ThingTemplateRef m_template;
	unsigned char m_unmodelled[0x30];
	Coord3D m_position;
};

class ExitInterface
{
public:
#define EXIT_SLOT(n) virtual void exitSlot##n();
	EXIT_SLOT(00) EXIT_SLOT(04) EXIT_SLOT(08) EXIT_SLOT(0C)
	EXIT_SLOT(10) EXIT_SLOT(14) EXIT_SLOT(18)
	virtual void setRallyPoint(const Coord3D *pos);
#undef EXIT_SLOT
};

class Drawable
{
public:
	// 0x00416D20, reached through the ILT 0x00043A77; see
	// game/GameEngine/Source/GameClient/DrawableGetDisplayName.cpp.
	char getDisplayName(UnicodeString &name) const;

	Bool isSelected() const { return m_selected; }

private:
	unsigned char m_unmodelled[0x3AC];
	Bool m_selected;
};

class Player
{
public:
	Int getPlayerIndex() const { return m_playerIndex; }

private:
	unsigned char m_unmodelled[0x24];
	Int m_playerIndex;
};

class LocomotorStore
{
public:
	const LocomotorTemplate *findLocomotorTemplate(NameKeyType key) const;
};

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};

// Retail 0x001BA9E0 is matched as Gen_001BA9E0::~Gen_001BA9E0 in Bfme5MultiMemberVectorDtors.cpp.
class Gen_001BA9E0
{
public:
	virtual ~Gen_001BA9E0();
};

class LocomotorSet : public Gen_001BA9E0
{
public:
	LocomotorSet();
	void addLocomotor(const LocomotorTemplate *lt);

	// 0x001B7450 zero-fills through +0x20 behind the vtable pointer.
	char m_unmodelled[0x20];
};

class Pathfinder
{
public:
	// 0x003EDF90 takes the locomotor set here; its pin types the slot as an int.
	Bool clientSafeQuickDoesPathExistRva003EDF90(Object *object, const Coord3D *from,
		const Coord3D *to, Int locomotorSet);
	Bool bfmePickBridge(const Vector3 &from, const Vector3 &to, Vector3 *pos);
};

class AI
{
public:
	Pathfinder *pathfinder() const { return m_pathfinder; }

private:
	unsigned char m_unmodelled[0x0C];
	Pathfinder *m_pathfinder;
};

class GameTextInterface
{
public:
#define TEXT_SLOT(n) virtual void textSlot##n();
	TEXT_SLOT(00) TEXT_SLOT(04) TEXT_SLOT(08) TEXT_SLOT(0C)
	TEXT_SLOT(10) TEXT_SLOT(14) TEXT_SLOT(18) TEXT_SLOT(1C)
	TEXT_SLOT(20) TEXT_SLOT(24)
#undef TEXT_SLOT
	virtual UnicodeString fetch(const char *label, Bool *exists = 0);
};

// The Unicode overload sits at slot 13; see
// game/GameEngine/Source/Common/System/SaveGame/GameStateSaveGame.cpp.
class InGameUI
{
public:
#define UI_SLOT(n) virtual void uiSlot##n();
	UI_SLOT(00) UI_SLOT(04) UI_SLOT(08) UI_SLOT(0C)
	UI_SLOT(10) UI_SLOT(14) UI_SLOT(18) UI_SLOT(1C)
	UI_SLOT(20) UI_SLOT(24) UI_SLOT(28) UI_SLOT(2C) UI_SLOT(30)
	virtual void message(UnicodeString message, ...);
#undef UI_SLOT
};

// The same integer overload and 0x70-byte storage as global rally feedback.
class AudioEventRTS
{
public:
	AudioEventRTS(const AsciiString &eventName, Int timeOfDay = 0);
	virtual ~AudioEventRTS();
	void setPosition(const Coord3D *position);
	void setPlayerIndex(Int playerIndex);

private:
	unsigned char m_unmodelled[0x6C];
};
typedef char AudioEventSizeCheck[sizeof(AudioEventRTS) == 0x70 ? 1 : -1];

class AudioClient
{
public:
#define AUDIO_SLOT(n) virtual void audioSlot##n();
	AUDIO_SLOT(00) AUDIO_SLOT(04) AUDIO_SLOT(08) AUDIO_SLOT(0C)
	AUDIO_SLOT(10) AUDIO_SLOT(14) AUDIO_SLOT(18) AUDIO_SLOT(1C)
	AUDIO_SLOT(20) AUDIO_SLOT(24) AUDIO_SLOT(28) AUDIO_SLOT(2C)
	AUDIO_SLOT(30) AUDIO_SLOT(34) AUDIO_SLOT(38) AUDIO_SLOT(3C) AUDIO_SLOT(40)
	virtual void addAudioEvent(AudioEventRTS *event);
#undef AUDIO_SLOT
};

class ControlBar
{
public:
	unsigned char m_unmodelled[0x24];
	Bool m_uiDirty;
};
static __forceinline void markControlBarDirty(ControlBar *cb)
{
	cb->m_uiDirty = true;
}

extern NameKeyGenerator *TheNameKeyGenerator;
extern AI *TheAI;
extern LocomotorStore *TheLocomotorStore;
extern "C" AudioClient *__identifier("?TheAudio@@3PAVAudioManager@@A");
#define TheAudioClientUpdate __identifier("?TheAudio@@3PAVAudioManager@@A")
extern GameTextInterface *TheGameText;
extern InGameUI *TheInGameUI;
extern ControlBar *TheControlBar;

// ?doSetRallyPoint@@YA_NPAVObject@@ABVCoord3D@@_NPBV1@@Z
Bool doSetRallyPoint(Object *object, const Coord3D &position,
	Bool showFeedback, const Object *positionSource)
{
	Bool isLocal = object->isLocallyControlled();
	Coord3D rallyPosition = position;

	// Retail calls nameToKey, then builds the LocomotorSet, then looks the
	// template up, so the key has to be a local of its own statement: a single
	// nested call would put the set's constructor first.
	NameKeyType key = TheNameKeyGenerator->nameToKey("HumanLocomotor");
	LocomotorSet locomotorSet;
	const LocomotorTemplate *locomotorTemplate = TheLocomotorStore->findLocomotorTemplate(key);
	locomotorSet.addLocomotor(locomotorTemplate);

	// Retail tests the optional position source first and jumps PAST the path
	// test into the copy at 0x00396E22, so the source polarity runs the other
	// way round: the path test is the fall-through and the copy is the else.
	if (!positionSource)
	{
		if (!TheAI->pathfinder()->clientSafeQuickDoesPathExistRva003EDF90(object,
					 &object->getPosition(), &rallyPosition, (Int)&locomotorSet) &&
			 !TheAI->pathfinder()->bfmePickBridge(object->getPosition(),
				rallyPosition, &rallyPosition))
		{
			if (isLocal && showFeedback)
			{
				TheInGameUI->message(TheGameText->fetch("GUI:RallyPointNoPath"));

				static AudioEventRTS rallyNotSet("UnableToSetRallyPoint");
				rallyNotSet.setPosition(&rallyPosition);
				TheAudioClientUpdate->addAudioEvent(&rallyNotSet);
			}
			return false;
		}
	}
	else
	{
		rallyPosition = positionSource->getPosition();
	}

	ExitInterface *exitInterface = object->getObjectExitInterface();
	if (!exitInterface)
		return false;
	exitInterface->setRallyPoint(&rallyPosition);

	if (isLocal && showFeedback)
	{
		UnicodeString message;
		UnicodeString name;
		Drawable *drawable = object->getDrawable();
		const WideChar *displayName;
		if (drawable && drawable->getDisplayName(name))
			displayName = name.str();
		else
			displayName = object->getDisplayName().str();

		message.format(TheGameText->fetch("GUI:RallyPointSet"), displayName);
		TheInGameUI->message(message);

		static AudioEventRTS rallyPointSet("RallyPointSet");
		rallyPointSet.setPosition(&rallyPosition);
		rallyPointSet.setPlayerIndex(
			object->getControllingPlayer()->getPlayerIndex());
		TheAudioClientUpdate->addAudioEvent(&rallyPointSet);

		if (drawable && drawable->isSelected())
			markControlBarDirty(TheControlBar);
	}

	return true;
}
