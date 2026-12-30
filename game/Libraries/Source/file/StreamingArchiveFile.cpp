// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// StreamingArchiveFile, retail block 0x009D20B0..0x009D23D7, vtable VA 0x01143CA8.
// EA's path for this unit is Libraries/Source/file/StreamingArchiveFile.cpp
// (WorldBuilder). The classes are spelled here in BFME's layout: the vendored Zero
// Hour headers omit File::lock()/unlock() and the mutex at +0x10. Evidence:
// targets/game/reverse/identity_evidence/file-library-streamingarchivefile.md

#include "../../../GameEngine/Include/Common/ScalarTypes.h"




#define FALSE false
#define TRUE true
#define NULL 0

#include "../WWVegas/WWLib/ascii_string.h"


class File
{
public:
	enum access
	{
		READ = 0x0001,
		WRITE = 0x0002,
		APPEND = 0x0004,
		TRUNCATE = 0x0010,
		TEXT = 0x0020,
		BINARY = 0x0040,
		STREAMING = 0x0100
	};

	enum seekMode { START, CURRENT, END };

	virtual ~File();
	virtual Bool open(const Char *filename, Int access = 0);
	virtual void close(void);
	virtual Int read(void *buffer, Int bytes);
	virtual Int write(const void *buffer, Int bytes);
	virtual Int seek(Int bytes, seekMode mode = CURRENT);
	virtual void nextLine(Char *buf, Int bufSize);
	virtual Bool scanInt(Int &newInt);
	virtual Bool scanReal(Real &newReal);
	virtual Bool scanString(AsciiString &newString);
	virtual Bool print(const Char *format, ...);
	virtual Int size(void);
	virtual Int position(void);
	virtual Char *readEntireAndClose(void);
	virtual File *convertToRAMFile(void);
	virtual void lock(void);
	virtual void unlock(void);

protected:
	AsciiString m_nameStr;
	Int m_access;
	Bool m_open;
	Bool m_deleteOnClose;
	void *m_mutex;
};

class RAMFile : public File
{
public:
	RAMFile();
	virtual Bool open(const Char *filename, Int access = 0);
	virtual void close(void);
	virtual Int read(void *buffer, Int bytes);
	virtual Int write(const void *buffer, Int bytes);
	virtual Int seek(Int bytes, seekMode mode = CURRENT);
	virtual void nextLine(Char *buf, Int bufSize);
	virtual Bool scanInt(Int &newInt);
	virtual Bool scanReal(Real &newReal);
	virtual Bool scanString(AsciiString &newString);
	virtual Bool open(File *file);
	virtual Bool openFromArchive(File *archiveFile, const AsciiString &filename, Int offset, Int size);
	virtual Bool copyDataToFile(File *localFile);
	virtual Char *readEntireAndClose(void);
	virtual File *convertToRAMFile(void);

protected:
	virtual ~RAMFile();

	Char *m_data;
	Int m_pos;
	Int m_size;
};

#include "StreamingArchiveFile.h"

class FileSystem
{
public:
	File *openFile(const Char *filename, Int access);
};

extern FileSystem *TheFileSystem;

class BFMEIndexBufferDebugStream
{
public:
	virtual BFMEIndexBufferDebugStream *Put_Unsigned(unsigned value);
	virtual void Slot04(void);
	virtual void Slot08(void);
	virtual void Slot0C(void);
	virtual void Slot10(void);
	virtual void Slot14(void);
	virtual void Slot18(void);
	virtual void Slot1C(void);
	virtual void Slot20(void);
	virtual void Slot24(void);
	virtual void Slot28(void);
	virtual void Slot2C(void);
	virtual void Slot30(void);
	virtual void Slot34(void);
	virtual BFMEIndexBufferDebugStream *Put_String(const char *text);
	virtual void Slot3C(void);
	virtual void Slot40(void);
	virtual void Slot44(void);
	virtual void Slot48(void);
	virtual BFMEIndexBufferDebugStream *Finish(int report);
};

struct Rva00889690Obj
{
public:
	virtual void Slot00(void); virtual void Slot04(void); virtual void Slot08(void); virtual void Slot0C(void);
	virtual void Slot10(void); virtual void Slot14(void); virtual void Slot18(void); virtual void Slot1C(void);
	virtual void Slot20(void); virtual void Slot24(void); virtual void Slot28(void); virtual void Slot2C(void);
	virtual void Slot30(void); virtual void Slot34(void); virtual void Slot38(void); virtual void Slot3C(void);
	virtual void Slot40(void); virtual void Slot44(void); virtual void Slot48(void); virtual void Slot4C(void);
	virtual void Slot50(void); virtual void Slot54(void); virtual void Slot58(void); virtual void Slot5C(void);
	virtual void Begin_Report(void);
	virtual void Slot64(void); virtual void Slot68(void);
	virtual BFMEIndexBufferDebugStream *Get_Stream(void *owner, void *context);
};

// Retail 0x01336E5C is ?g_Rva00F36E5C@@3PAXA (data_rows.csv,
// debug/Rva00F36E5C.cpp); g_rva00889690 was only a pin.
extern void *g_Rva00F36E5C;
#define g_rva00889690 ( *(Rva00889690Obj **)&g_Rva00F36E5C )
extern void _bfme_debugRecordCallsite(int kind);

// ??0StreamingArchiveFile@@QAE@XZ
StreamingArchiveFile::StreamingArchiveFile()
{
	m_file = NULL;
	m_startingPos = 0;
	m_curPos = 0;
}

// ??1StreamingArchiveFile@@MAE@XZ
StreamingArchiveFile::~StreamingArchiveFile()
{
	File::close();
}

// ?open@StreamingArchiveFile@@UAE_NPBDH@Z
Bool StreamingArchiveFile::open(const Char *filename, Int access)
{
	File *file = TheFileSystem->openFile(filename, access);

	if (file == NULL) {
		return FALSE;
	}

	return (open(file) != NULL);
}

// ?open@StreamingArchiveFile@@UAE_NPAVFile@@@Z
Bool StreamingArchiveFile::open(File *file)
{
	return TRUE;
}

// ?close@StreamingArchiveFile@@UAEXXZ
void StreamingArchiveFile::close(void)
{
	File::close();
}

// ?read@StreamingArchiveFile@@UAEHPAXH@Z
Int StreamingArchiveFile::read(void *buffer, Int bytes)
{
	if (!m_file) {
		return 0;
	}

	m_file->lock();
	m_file->seek(m_startingPos + m_curPos, File::START);

	if (bytes + m_curPos > m_size) {
		bytes = m_size - m_curPos;
	}

	Int bytesRead = m_file->read(buffer, bytes);
	m_file->unlock();
	m_curPos += bytesRead;

	return bytesRead;
}

// ?write@StreamingArchiveFile@@UAEHPBXH@Z
Int StreamingArchiveFile::write(const void *buffer, Int bytes)
{
	return -1;
}

// ?seek@StreamingArchiveFile@@UAEHHW4seekMode@File@@@Z
Int StreamingArchiveFile::seek(Int pos, seekMode mode)
{
	Int newPos;

	switch (mode) {
		case END:
			newPos = m_size + pos;
			break;
		case CURRENT:
			newPos = m_curPos + pos;
			break;
		case START:
			newPos = pos;
			break;
		default:
			return -1;
	}

	if (newPos < 0) {
		newPos = 0;
	} else if (newPos > m_size) {
		newPos = m_size;
	}

	m_curPos = newPos;

	return newPos;
}

// ?openFromArchive@StreamingArchiveFile@@UAE_NPAVFile@@ABVAsciiString@@HH@Z
Bool StreamingArchiveFile::openFromArchive(File *archiveFile, const AsciiString &filename, Int offset, Int size)
{
	if (archiveFile == NULL) {
		return FALSE;
	}

	if (File::open(filename.str(), File::READ | File::BINARY | File::STREAMING) == FALSE) {
		return FALSE;
	}

	m_file = archiveFile;
	m_startingPos = offset;
	RAMFile::m_size = size;
	m_curPos = 0;

	if (m_file->seek(offset, File::START) != offset) {
		return FALSE;
	}

	if (m_file->seek(size) != m_startingPos + size) {
		return FALSE;
	}

	m_file->seek(offset, File::START);

	unsigned short compressionMarker = 0;
	if (m_file->read(&compressionMarker, 2) != 2) {
		return FALSE;
	}

	if (compressionMarker == 0x15fb) {
		_bfme_debugRecordCallsite(1);
		g_rva00889690->Begin_Report();
		BFMEIndexBufferDebugStream *stream = g_rva00889690->Get_Stream(0, 0);
		stream->Put_String("Streaming from a compressed archive file is not supported")->Finish(1);
	}

	m_file->seek(offset, File::START);

	m_nameStr = filename;
	return TRUE;
}
