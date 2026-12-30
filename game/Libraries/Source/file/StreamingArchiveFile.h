#pragma once

// StreamingArchiveFile: reads a file straight out of the archive that holds it.
// WorldBuilder names this header (libraries/source/file/StreamingArchiveFile.h).
// Include it after File and RAMFile, which have no header of their own yet.

class StreamingArchiveFile : public RAMFile
{
public:
	StreamingArchiveFile();
	virtual Bool open(const Char *filename, Int access = 0);
	virtual void close(void);
	virtual Int read(void *buffer, Int bytes);
	virtual Int write(const void *buffer, Int bytes);
	virtual Int seek(Int bytes, seekMode mode = CURRENT);

	// Defined in the class, as Zero Hour's header does: retail emits these seven
	// straight after the constructor, 0x009D20D0..0x009D2132.
	virtual void nextLine(Char *buf, Int bufSize) {}
	virtual Bool scanInt(Int &newInt) { return FALSE; }
	virtual Bool scanReal(Real &newReal) { return FALSE; }
	virtual Bool scanString(AsciiString &newString) { return FALSE; }

	virtual Bool open(File *file);
	virtual Bool openFromArchive(File *archiveFile, const AsciiString &filename, Int offset, Int size);
	virtual Bool copyDataToFile(File *localFile) { return FALSE; }
	virtual Char *readEntireAndClose(void) { return NULL; }
	virtual File *convertToRAMFile(void) { return this; }

protected:
	virtual ~StreamingArchiveFile();

	File *m_file;			// +0x20, the archive this file streams from
	Int m_startingPos;		// +0x24
	Int m_curPos;			// +0x28
};
