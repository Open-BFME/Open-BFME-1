// cl: /DNDEBUG /DWIN32 /MD /EHsc /Oi /Iinputs/reference/shims/iniexception /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
//
// HordeContainModuleData::parseComboInfo, retail 0x0023E5F0, 1017 bytes.
//
// The HordeContain FieldParse table at 0x00CAF700 pairs the key "ComboHorde"
// (string at 0x00CAF664) with the ILT thunk 0x0004A417, which jumps here. The
// body was a byte dump named WeaponStore::postProcessLoad; evidence for the name:
// targets/game/reverse/identity_evidence/0023e5f0-parse-combo-info.md

typedef int Int;

#include <string.h>

extern "C" __declspec(dllimport) int __cdecl _strcmpi(const char *a, const char *b);

// class-gate: allow AsciiString retail calls its out-of-line constructor (ILT 0x00012C42) for the by-value setEventName argument, ascii_string.h always inlines it
class AsciiString
{
public:
	AsciiString() { m_data = 0; }
	AsciiString(const char *text);
	AsciiString(const AsciiString &that);
	~AsciiString() { releaseBuffer(); }
	AsciiString &operator=(const char *text);

private:
protected:
	void releaseBuffer();
private:
	void *m_data;
};

struct AsciiStringData
{
	int refCount;
	unsigned short length;
	unsigned short capacity;
	char data[1];
};

// The part of WWLib's StringBase that the in-place strings use; string_base.h
// itself brings an AsciiString whose constructor is always inline.
template <class T> class StringBase
{
	friend class ComboHordeString;

public:
	void concat(const T *text);
	const T *str() const { return m_data ? m_data->data : ""; }

private:
	StringBase(const T *text);
	~StringBase() { releaseBuffer(); }
	void releaseBuffer();

	AsciiStringData *m_data;
};

class ComboHordeString : public StringBase<char>
{
public:
	ComboHordeString(const char *text) : StringBase<char>(text) {}
	~ComboHordeString() {}
};

#include "Common/INIException.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	const char *getNextToken(const char *seps);
	const char *getNextTokenOrNull(const char *seps);
	const char *getSepsColon(void) const { return m_sepsColon; }

	char m_unreconstructed_000[0x41c];
	const char *m_sepsColon;
};

class RefCountedThing
{
public:
	virtual ~RefCountedThing();

	Int m_refCount;
};

class AudioEventInfoRef
{
public:
	~AudioEventInfoRef();

	RefCountedThing *m_ptr;
};

class AudioManager
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
	virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
	virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
	virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
	virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
	virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
	virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
	virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55();
	virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
	virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63();
	virtual void slot64(); virtual void slot65(); virtual void slot66(); virtual void slot67();
	virtual void slot68(); virtual void slot69();
	virtual AudioEventInfoRef lookupAudioEventInfo(const ComboHordeString &eventName);
};

extern AudioManager *TheAudio;

class Rva000B3FA0Thing;

class Rva000B3FA0Owner
{
public:
	void bfmeSet(Rva000B3FA0Thing **src);
};

class AudioEventRTS
{
public:
	void setEventName(AsciiString name);

	unsigned char m_pad[0x70];
};

class BfmeAudioPairState
{
public:
	BfmeAudioPairState();

	AsciiString m_firstName;
	AsciiString m_secondName;
	AudioEventRTS m_firstEvent;
	AudioEventRTS m_secondEvent;
};

class BFMEIndexBufferDebugStream
{
public:
	virtual BFMEIndexBufferDebugStream *Put_Unsigned(unsigned value);
	virtual void Slot04();
	virtual void Slot08();
	virtual void Slot0C();
	virtual void Slot10();
	virtual void Slot14();
	virtual void Slot18();
	virtual void Slot1C();
	virtual void Slot20();
	virtual void Slot24();
	virtual void Slot28();
	virtual void Slot2C();
	virtual void Slot30();
	virtual void Slot34();
	virtual BFMEIndexBufferDebugStream *Put_String(const char *text);
	virtual void Slot3C();
	virtual void Slot40();
	virtual void Slot44();
	virtual void Slot48();
	virtual BFMEIndexBufferDebugStream *Finish(int report);
};

class BFMEIndexBufferDebugClass
{
public:
	virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0C();
	virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1C();
	virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2C();
	virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3C();
	virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4C();
	virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5C();
	virtual void Begin_Report();
	virtual void Slot64(); virtual void Slot68();
	virtual BFMEIndexBufferDebugStream *Get_Stream(void *owner, void *context);
};

extern "C" BFMEIndexBufferDebugClass *__identifier("?g_Rva00F36E5C@@3PAXA");
#define g_BFMEIndexBufferDebug __identifier("?g_Rva00F36E5C@@3PAXA")
extern void _bfme_debugRecordCallsite(int kind);
bool __cdecl _bfme_debugReportingEnabled(void);

struct Gen_t_0023da20_p4pod
{
	BfmeAudioPairState *m_entry;
};

#include <vector>

typedef _STL::vector<Gen_t_0023da20_p4pod> BfmeComboHordeVector;

__forceinline const char *parseComboHordeSound(INI *ini, BfmeAudioPairState *entry,
	AudioEventRTS BfmeAudioPairState::*event, const char *voiceSuffix)
{
	const char *soundName = ini->getNextToken(ini->getSepsColon());
	AudioEventInfoRef ref = TheAudio->lookupAudioEventInfo(ComboHordeString(soundName));
	if (!ref.m_ptr)
	{
		if (_strcmpi(soundName, "NoSound") != 0
			&& _bfme_debugReportingEnabled())
		{
			_bfme_debugRecordCallsite(1);
			g_BFMEIndexBufferDebug->Begin_Report();
			BFMEIndexBufferDebugStream *stream =
				g_BFMEIndexBufferDebug->Get_Stream(0, 0);
			stream->Put_String("Unknown sound '")->Put_String(soundName)
				->Put_String(voiceSuffix)->Finish(2);
		}
	}

	(entry->*event).setEventName(AsciiString(soundName));
	((Rva000B3FA0Owner *)&(entry->*event))->bfmeSet((Rva000B3FA0Thing **)&ref);

	return ini->getNextTokenOrNull(ini->getSepsColon());
}

class HordeContainModuleData
{
public:
	static void parseComboInfo(INI *ini, void *instance, void *store, const void *userData);
};

// One ComboHorde line: Target, Result, then the optional InitiateVoice and
// InitiateVoice2 sounds. Copying `store` to a typed local up front matters: the
// parameter is then never read in the block that ends the function, so its
// stack slot is free for the message string (frame 0x18 instead of 0x1C).
void HordeContainModuleData::parseComboInfo(INI *ini, void *instance, void *store,
	const void *userData)
{
	Gen_t_0023da20_p4pod slot;
	slot.m_entry = new BfmeAudioPairState;
	BfmeComboHordeVector *vec = (BfmeComboHordeVector *)store;
	const char *token = ini->getNextTokenOrNull(ini->getSepsColon());

	if (token == 0 || strcmp(token, "Target") != 0)
		throw INIException(3, "'Target' expected");

	slot.m_entry->m_firstName = ini->getNextToken(ini->getSepsColon());

	token = ini->getNextTokenOrNull(ini->getSepsColon());
	if (token == 0 || strcmp(token, "Result") != 0)
		throw INIException(3, "'Result' expected");

	slot.m_entry->m_secondName = ini->getNextToken(ini->getSepsColon());

	token = ini->getNextTokenOrNull(ini->getSepsColon());
	if (token != 0)
	{
		if (strcmp(token, "InitiateVoice") == 0)
		{
			token = parseComboHordeSound(ini, slot.m_entry, &BfmeAudioPairState::m_firstEvent,
				"' requested for HordeContain's InitiateVoice");
		}

		if (token != 0)
		{
			if (strcmp(token, "InitiateVoice2") == 0)
			{
				token = parseComboHordeSound(ini, slot.m_entry, &BfmeAudioPairState::m_secondEvent,
					"' requested for HordeContain's InitiateVoice2");
			}

			if (token != 0)
			{
				ComboHordeString message("Unknown key '");
				message.concat(token);
				message.concat("' in HordeContain's ComboHorde line");
				throw INIException(3, message.str());
			}
		}
	}

	vec->push_back(slot);
}
