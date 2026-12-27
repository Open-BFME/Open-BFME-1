// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// ?transferBytesToPlayBuffer@MilesAudioManager@@QAEXPAUStreamSlot006B7E70@@I@Z
//
// Refills one 0x40-byte buffered-stream slot up to a byte offset. The matched
// starter at 0x006B7E70 (BufferedStreamStarter006B7E70.cpp) calls it through ILT
// 0x00029910 with the slot and its buffer size. The two diagnostics name the
// +0x34/+0x38 checks ("Sample rate mismatch" / "Bit depth mismatch"); the event's
// +0x60 field takes setNextPlayPortion's values, and +0x3C of its event info
// (+0x08) holds AC_LOOP in bit 0, as in Zero Hour's AudioEventRTS.

#include <string.h>
#include <algorithm>
#include "ascii_string.h"

typedef int Int;
typedef unsigned int UnsignedInt;
typedef bool Bool;

extern "C" AsciiString __identifier("?TheEmptyString@AsciiString@@2V1@A");
#define Rva01336E50EmptyString __identifier("?TheEmptyString@AsciiString@@2V1@A")

struct WaveInfo006B5A80
{
	Int format;
	void *data;
	UnsignedInt size;
	Int rate;
	Int bits;
	Int channels;
	UnsignedInt extra[3];
};

// Layout as the matched ??1BfmeRecordBQ@@QAE@XZ (OpenAudioFile.cpp) sees it.
class BfmeRecordBQ
{
public:
	AsciiString m_name;
	Int m_owner;
	WaveInfo006B5A80 m_waveInfo;
	char *m_file;
	Int m_accountingValue;
	Int m_openCount;
	Int m_stamp;
	Int m_bucket;
	unsigned char m_compressed;
	unsigned char m_active;
	unsigned char m_reserved;
};

class Rva00690FF0Handle
{
public:
	~Rva00690FF0Handle();

	BfmeRecordBQ *m_pointer;
};

class Rva006911A0Handle
{
public:
	Rva00690FF0Handle construct();

	BfmeRecordBQ *record() const { return *(BfmeRecordBQ *const volatile *)&m_pointer; }
	Bool hasActiveRecord() const { BfmeRecordBQ *p = record(); return p && p->m_active; }
	Bool lacksUsableRecord() const { BfmeRecordBQ *p = record(); return !p || p->m_reserved; }
	Bool lacksSettledRecord() const { BfmeRecordBQ *p = record(); return !p || p->m_bucket < 2; }
	const AsciiString &recordName() const
	{
		BfmeRecordBQ *p = record(); return p ? p->m_name : Rva01336E50EmptyString;
	}

	BfmeRecordBQ *m_pointer;
};

class Rva00691140Handle : public Rva006911A0Handle
{
public:
	Rva00691140Handle &operator=(const Rva00691140Handle &other);
};

class Rva006910F0Handle : public Rva00691140Handle
{
public:
	~Rva006910F0Handle();
};

// The +0x1C file reference (release at 0x00691080).
class Rva00691080
{
public:
	void go();

	BfmeRecordBQ *record() const { return *(BfmeRecordBQ *const volatile *)&m_pointer; }
	const WaveInfo006B5A80 *info() const
	{
		BfmeRecordBQ *p = record();
		return p ? &p->m_waveInfo : 0;
	}

	char *data() const
	{
		BfmeRecordBQ *p = record();
		return p ? p->m_file : 0;
	}

	BfmeRecordBQ *m_pointer;
};

enum PortionToPlay
{
	PP_Attack,
	PP_Sound,
	PP_Decay,
	PP_Done
};

enum
{
	AC_LOOP = 0x1
};

struct AudioEventInfo006B5A80
{
	unsigned char m_bfme00[0x3c];
	Int m_control;
};

// Retail 0x000B3BF0, reached through ILT 0x0000FA1F on the same event.
class RvaAudioEventFilenameForPortion
{
public:
	AsciiString getFilenameForPlayPortion();
};

class AudioEventRTS
{
public:
	void setFlag48() { m_flag48 = true; }
	void setNextPlayPortion(PortionToPlay portion);
	PortionToPlay getNextPlayPortion() const { return *(const volatile PortionToPlay *)&m_portionToPlayNext; }
	const AudioEventInfo006B5A80 *getAudioEventInfo() const { return m_eventInfo; }
	const AsciiString &getEventName() const { return m_eventName; }

	unsigned char m_bfme00[0x08];
	AudioEventInfo006B5A80 *m_eventInfo;
	unsigned char m_bfme0C[0x14 - 0x0c];
	AsciiString m_eventName;
	unsigned char m_bfme18[0x48 - 0x18];
	Bool m_flag48;
	unsigned char m_bfme49[0x60 - 0x49];
	PortionToPlay m_portionToPlayNext;
};

// The slot's +0x08 event reference.
class AudioEventRef
{
public:
	AudioEventRTS *operator->() const { return ptr; }
	RvaAudioEventFilenameForPortion *filenames() const { return (RvaAudioEventFilenameForPortion *)ptr; }

	AudioEventRTS *ptr;
};

struct StreamSlot006B7E70
{
	unsigned char m_pad00[4];
	UnsignedInt m_request;
	AudioEventRef m_event;
	unsigned char m_pad0c[8];
	unsigned char *m_destination;
	UnsignedInt m_destinationLength;
	Rva00691080 m_source;
	Rva00691140Handle m_handle20;
	Rva00691140Handle m_handle24;
	Int m_sourceEnd;
	Int m_sourcePosition;
	UnsignedInt m_destinationPosition;
	Int m_sampleRate;
	Int m_bitsPerSample;
	Bool m_complete;
	unsigned char m_pad3d[3];
};

typedef char StreamSlot006B7E70MustBe40[(sizeof(StreamSlot006B7E70) == 0x40) ? 1 : -1];

// The +0xB00 worker.
class Rva00694710AudioWorker
{
public:
	Rva006910F0Handle rva00694130(const AudioEventRef &event, Int mode);
	Rva006910F0Handle rva00693B90(const AsciiString &name, Int mode);
};

class BfmeAwakenLog
{
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30(); virtual void v34(); virtual BfmeAwakenLog *v38(const char *message);
	virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48();
	virtual BfmeAwakenLog *v4c(Int value);
};

class BfmeAwakenDebug
{
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
	virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
	virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
	virtual void v60();
	virtual void v64(); virtual void v68();
	virtual BfmeAwakenLog *v6c(Int first, Int second);
};

extern void *g_Rva00F36E5C;
#define TheBfmeAwakenDebug (*(BfmeAwakenDebug **)&g_Rva00F36E5C)
extern bool _bfme_debugReportingEnabled();
extern void _bfme_debugRecordCallsite(Int kind);

inline BfmeAwakenLog *write006B5A80(BfmeAwakenLog *log, const AsciiString &text)
{
	log->v38(text.str());
	return log;
}

#define REPORT(chain) (_bfme_debugReportingEnabled() && \
	(_bfme_debugRecordCallsite(1), TheBfmeAwakenDebug->v60(), \
	 (chain)->v4c(2), true))

class FileRef006B7E70;

class BufferedStreamStarter006B7E70
{
public:
	void attach(StreamSlot006B7E70 *slot, FileRef006B7E70 *file, Int mode);
};

// The matched callers see the manager as BufferedStreamStarter006B7E70.
class MilesAudioManager
{
public:
	void transferBytesToPlayBuffer(StreamSlot006B7E70 *slot, UnsignedInt end);

private:
	void attach(StreamSlot006B7E70 *slot, const Rva00690FF0Handle &file, Int mode)
	{
		((BufferedStreamStarter006B7E70 *)this)->attach(slot, (FileRef006B7E70 *)&file, mode);
	}

	unsigned char m_pad00[0xb00];
	Rva00694710AudioWorker *m_worker;
};

void MilesAudioManager::transferBytesToPlayBuffer(StreamSlot006B7E70 *slot, UnsignedInt end)
{
	Bool done = false;
	Int passes = 0;

	while (!done)
	{
		++passes;

		const UnsignedInt pos = slot->m_destinationPosition;
		const Int target = *(volatile UnsignedInt *)&end;
		Int remaining;
		*(UnsignedInt *)&remaining = target - pos;
		if (remaining == 0)
			return;
		if (passes == 15)
		{
			slot->m_source.go();
			return;
		}

		if (slot->m_source.record() == 0)
		{
			AudioEventRef &event = slot->m_event;

			if (event->getNextPlayPortion() == PP_Done)
			{
				memset(slot->m_destination + pos, 0, remaining);

				slot->m_destinationPosition = target;
				if (slot->m_destinationPosition >= slot->m_destinationLength)
				{
					slot->m_complete = true;
					slot->m_destinationPosition = 0;
				}
			}
			else
			{
				if (event->getNextPlayPortion() == PP_Decay)
				{
					Rva00691140Handle &decay = slot->m_handle24;
					if (decay.hasActiveRecord())
					{
						event->setFlag48();
						attach(slot, decay.construct(), 1);
					}
					else if (!decay.record())
					{
						decay = m_worker->rva00694130(event, 2);
						if (decay.hasActiveRecord())
						{
							event->setFlag48();
							attach(slot, decay.construct(), 1);
						}
					}
					else if (decay.lacksUsableRecord())
						event->setNextPlayPortion(PP_Done);
					else if (decay.lacksSettledRecord())
						decay = m_worker->rva00693B90(decay.recordName(), 2);
				}
				else if (event->getNextPlayPortion() != PP_Done)
				{
					Rva00691140Handle &sound = slot->m_handle20;
					if (sound.lacksUsableRecord())
						sound = m_worker->rva00694130(event, 2);
					else if (!sound.hasActiveRecord() && sound.lacksSettledRecord())
						sound = m_worker->rva00693B90(sound.recordName(), 2);
				}

				if (slot->m_handle20.hasActiveRecord())
				{
					switch (event->getNextPlayPortion())
					{
						case PP_Decay:
							if (slot->m_source.record())
								break;
							if (!(event->getAudioEventInfo()->m_control & AC_LOOP))
								break;
							// fall through
						default:
							attach(slot, slot->m_handle20.construct(), 0);
							break;
						case PP_Done:
							break;
					}
				}

				if (slot->m_source.record())
				{
					const WaveInfo006B5A80 *info = slot->m_source.info();
					if (info->bits != slot->m_bitsPerSample)
					{
						REPORT(write006B5A80(write006B5A80(TheBfmeAwakenDebug->v6c(0, 0)->v38("AUDIO: Bit depth mismatch. When two .wav files are played with no delay between them, they must both have the exact same bits/sample. (Error appears in AudioEvent '"), event->getEventName())
							->v38("'. .WAV is '"), event.filenames()->getFilenameForPlayPortion())
							->v38("'"));
						slot->m_sourcePosition = slot->m_sourceEnd;
					}
					if (info->rate != slot->m_sampleRate)
					{
						REPORT(write006B5A80(write006B5A80(TheBfmeAwakenDebug->v6c(0, 0)->v38("AUDIO: Sample rate mismatch. When two .wav files are played with no delay between them, they must both have the exact same samples/second. (Error appears in AudioEvent '"), event->getEventName())
							->v38("'. .WAV is '"), event.filenames()->getFilenameForPlayPortion())
							->v38("'"));
						slot->m_sourcePosition = slot->m_sourceEnd;
					}
				}
			}
		}

		if (slot->m_source.record() == 0)
			return;

		Int available = slot->m_sourceEnd - slot->m_sourcePosition;
		const Int &count = _STL::min(remaining, available);
		memcpy(slot->m_destination + slot->m_destinationPosition,
			slot->m_source.data() + slot->m_sourcePosition, count);

		if (remaining >= available)
		{
			slot->m_sourcePosition += available;
			slot->m_destinationPosition += available;
			if (slot->m_destinationPosition >= slot->m_destinationLength)
			{
				slot->m_destinationPosition = 0;
				slot->m_complete = true;
			}

			slot->m_source.go();
		}
		else
		{
			slot->m_sourcePosition += remaining;
			slot->m_destinationPosition = end;
			if (end >= slot->m_destinationLength)
			{
				slot->m_complete = true;
				slot->m_destinationPosition = 0;
			}
			done = true;
		}
	}
}
