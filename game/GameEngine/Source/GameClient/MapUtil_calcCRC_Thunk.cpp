// cl: /DNDEBUG /MD /EHsc
// Canonical MapUtil CRC helper, retail 0x00450560.

#include "../../Include/Common/ScalarTypes.h"
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

extern "C" char *__cdecl strcpy(char *, const char *);
extern "C" unsigned int __cdecl strlen(const char *);
extern "C" void *__cdecl memset(void *, int, unsigned int);
extern "C" __declspec(dllimport) char *__cdecl strncpy(char *, const char *, unsigned int);
// The call through ILT 0x0000A984 reaches the packet CRC at 0x00065250.
UnsignedInt BFMEComputeCRC(const UnsignedByte *data, UnsignedInt length, UnsignedInt crc);

class File
{
public:
	virtual void destroy();
	virtual bool open(const char *filename, Int access);
	virtual void close();
	virtual Int read(void *buffer, Int bytes) = 0;
};

class FileSystem
{
public:
	File *openFile(const char *filename, Int access);
};

extern FileSystem *TheFileSystem;

UnsignedInt calcCRC(AsciiString dirName, AsciiString fname)
{
	AsciiString asciiFile;
	char tempBuf[260];
	char filenameBuf[260];
	Int length = 0;
	strcpy(tempBuf, fname.str());
	length = strlen(tempBuf);
	if (length >= 4)
	{
		memset(filenameBuf, 0, 260);
		strncpy(filenameBuf, tempBuf, length - 4);
	}

	asciiFile = fname;
	File *fp = TheFileSystem->openFile(asciiFile.str(), 1);
	if (!fp)
		return 0;

	UnsignedInt theCRC = 0;
	UnsignedByte buf[4096];
	Int num;
	while ((num = fp->read(buf, 4096)) > 0)
		theCRC = BFMEComputeCRC(buf, num, theCRC);

	fp->close();
	return theCRC;
}
