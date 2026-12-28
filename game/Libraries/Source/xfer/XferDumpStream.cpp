// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// Retail 0x009D9D90 (5,472 B): reads a tagged save stream ('EALA', version 'RTS1' or 'RTS2')
// record by record and writes it to a second file as indented text. Writes nothing and
// returns false when the header is wrong or the stream carries no tags.
// Donor: Open-BFME-2 Code/GameEngine/Source/Common/System/XferSaveAsText.cpp, Rva0060DFB5.

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
// stlport
#include <string>
#include <vector>
#include "../WWVegas/WWLib/ascii_string.h"
#include "../WWVegas/WWLib/unicode_string.h"

typedef bool Bool;
typedef int Int;
typedef unsigned int UnsignedInt;
typedef float Real;
typedef __int64 Int64;
typedef signed char Byte;
typedef unsigned char UnsignedByte;
typedef short Short;
typedef unsigned short UnsignedShort;
#define TRUE true
#define FALSE false

class File
{
public:
	enum seekMode { START, CURRENT, END };

	virtual ~File();
	virtual Bool open(const char *name, Int access);
	virtual void close();
	virtual Int read(void *buffer, Int bytes);
	virtual Int write(const void *buffer, Int bytes);
	virtual Int seek(Int bytes, seekMode mode);
};

class XferException
{
public:
	XferException(int tag, const char *format, ...);

	char *text;
	int tagValue;
};

// Retail throws through the throw info at VA 0x011DFE5C, which the ledger records under this name.
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *object, void *throwInfo);
extern int g_guardTargetTypeThrowInfo;

// Each throw site keeps its own exception slot in the frame, as retail does.
struct XferExceptionStorage
{
	char *text;
	int tagValue;
};

inline UnicodeString::UnicodeString() : m_text(0) {}
inline UnicodeString::~UnicodeString() { reinterpret_cast<StringBase<unsigned short> *>(this)->clear(); }

// Retail 0x009D9110 (77 B): matched in Gen009D9360.cpp.
static __declspec(noinline) void taggedPrint(File *output, const char *format, ...)
{
	char buffer[1024];
	va_list args;
	va_start(args, format);
	_vsnprintf(buffer, sizeof(buffer), format, args);
	va_end(args);
	output->write(buffer, strlen(buffer));
}

// Retail 0x009D9160 (26 B): matched in xfer_debug.cpp.
static __declspec(noinline) void taggedIndent(File *output, Int levels)
{
	for (; levels != 0; --levels)
		output->write("\t", 1);
}

Bool _bfme_dumpXferStream(File *input, File *output)
{
	Int enumFour;
	UnsignedInt magic;
	UnsignedInt streamVersion;
	UnsignedInt options;
	UnsignedInt flags;

	if (input->read(&magic, 4) != 4)
		return FALSE;
	if (input->read(&streamVersion, 4) != 4)
		return FALSE;
	if (magic != 'EALA' || (streamVersion != 'RTS1' && streamVersion != 'RTS2'))
		return FALSE;
	options = 0;
	if (streamVersion != 'RTS1')
		input->read(&options, 4);
	if (input->read(&flags, 4) != 4 || (flags & 1) == 0)
		return FALSE;

	std::vector<std::string> blocks;
	std::vector<std::string> names;
	UnsignedInt type;
	Bool afterBlock = FALSE;

	for (;;)
	{
		if (input->read(&type, 4) != 4)
		{
			XferExceptionStorage streamError;
			reinterpret_cast<XferException *>(&streamError)->XferException::XferException(1, 0);
			_CxxThrowException(&streamError, &g_guardTargetTypeThrowInfo);
		}
		if (type == 'END')
			return TRUE;
		XferExceptionStorage lengthError;
		XferExceptionStorage indexReadError;
		XferExceptionStorage indexRangeError;
		XferExceptionStorage nameError;
		XferExceptionStorage blockError;
		XferExceptionStorage typeError;
		switch (type)
		{
			case 'c2d':
			{
				Real values[2];
				input->read(&values[0], 4);
				input->read(&values[1], 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "x:%1.6f,y:%1.6f (0xX:%08x,0xY:%08x) [coord2d]\n",
					values[0], values[1], *(UnsignedInt *)&values[0], *(UnsignedInt *)&values[1]);
				afterBlock = FALSE;
				break;
			}
			case 'c3d':
			{
				Real values[3];
				input->read(&values[0], 4);
				input->read(&values[1], 4);
				input->read(&values[2], 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "x:%1.6f,y:%1.6f,z:%1.6f (HexX:%08x,HexY:%08x,HexZ:%08x) [coord3d]\n",
					values[0], values[1], values[2], *(UnsignedInt *)&values[0], *(UnsignedInt *)&values[1], *(UnsignedInt *)&values[2]);
				afterBlock = FALSE;
				break;
			}
			case 'i64':
			{
				Int64 values;
				input->read(&values, 8);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%I64i=0x%I64x [int64]\n", values, values);
				afterBlock = FALSE;
				break;
			}
			case 'int':
			{
				Int values;
				input->read(&values, 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%i=0x%x [int]\n", values, values);
				afterBlock = FALSE;
				break;
			}
			case 'r2d':
			{
				Real values[4];
				input->read(&values[0], 4);
				input->read(&values[1], 4);
				input->read(&values[2], 4);
				input->read(&values[3], 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "x:%1.6f,y:%1.6f to x:%1.6f,y:%1.6f (0xX:%08x,0xY:%08x to 0xX:%08x,0xY:%08x) [region2d]\n",
					values[0], values[1], values[2], values[3], *(UnsignedInt *)&values[0], *(UnsignedInt *)&values[1], *(UnsignedInt *)&values[2], *(UnsignedInt *)&values[3]);
				afterBlock = FALSE;
				break;
			}
			case 'r3d':
			{
				Real values[6];
				input->read(&values[0], 4);
				input->read(&values[1], 4);
				input->read(&values[2], 4);
				input->read(&values[3], 4);
				input->read(&values[4], 4);
				input->read(&values[5], 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "x:%1.6f,y:%1.6f,z:%1.6f to x:%1.6f,y:%1.6f,z:%1.6f (0xX:%08x,0xY:%08x,0xZ:%08x to 0xX:%08x,0xY:%08x,0xZ:%08x) [region3d]\n",
					values[0], values[1], values[2], values[3], values[4], values[5], *(UnsignedInt *)&values[0], *(UnsignedInt *)&values[1], *(UnsignedInt *)&values[2], *(UnsignedInt *)&values[3], *(UnsignedInt *)&values[4], *(UnsignedInt *)&values[5]);
				afterBlock = FALSE;
				break;
			}
			case 'raw':
			{
				if (afterBlock)
				{
					taggedPrint(output, "\n");
					afterBlock = FALSE;
				}
				UnsignedInt len;
				input->read(&len, 4);
				if (len == 0)
				{
					taggedIndent(output, blocks.size());
					taggedPrint(output, "--- 0 raw bytes\n");
					break;
				}
				Byte buffer[16];
				UnsignedInt limit = 16;
				for (UnsignedInt at = 0; at < len; at += 16, limit += 16)
				{
					UnsignedInt count = limit <= len ? 16 : len - at;
					input->read(buffer, count);
					taggedIndent(output, blocks.size());
					taggedPrint(output, "%04x", at);
					for (UnsignedInt i = 0; i < 16; ++i)
					{
						if ((i & 7) == 0)
							taggedPrint(output, " ");
						if (at + i < len)
							taggedPrint(output, " %02x", (UnsignedByte)buffer[i]);
						else
							taggedPrint(output, "   ");
					}
					taggedPrint(output, "  ");
					for (UnsignedInt column = 0; column < 16; ++column)
					{
						if (at + column >= len)
							break;
						taggedPrint(output, "%c", (UnsignedByte)buffer[column] > 0x20 ? (UnsignedByte)buffer[column] : '.');
					}
					taggedPrint(output, "\n");
				}
				break;
			}
			case 'rgb':
			{
				Real values[3];
				input->read(&values[0], 4);
				input->read(&values[1], 4);
				input->read(&values[2], 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "r:%1.3f,g:%1.3f,b:%1.3f (0xR:%08x,0xG:%08x,0xB:%08x) [rgb]\n",
					values[0], values[1], values[2], *(UnsignedInt *)&values[0], *(UnsignedInt *)&values[1], *(UnsignedInt *)&values[2]);
				afterBlock = FALSE;
				break;
			}
			case 'ver':
			{
				UnsignedByte values;
				input->read(&values, 1);
				taggedIndent(output, blocks.size());
				taggedPrint(output, "version: %i\n", (UnsignedInt)values);
				afterBlock = FALSE;
				break;
			}
			case 'BLOK':
			case 'DSCR':
			{
				UnsignedByte len;
				if (input->read(&len, 1) != 1)
				{
					reinterpret_cast<XferException *>(&lengthError)->XferException::XferException(1, 0);
					_CxxThrowException(&lengthError, &g_guardTargetTypeThrowInfo);
				}
				char name[256];
				if (len == 0)
				{
					name[0] = 0;
				}
				else if (len == 0xff)
				{
					UnsignedInt index;
					if (input->read(&index, 4) != 4)
					{
						reinterpret_cast<XferException *>(&indexReadError)->XferException::XferException(1, 0);
						_CxxThrowException(&indexReadError, &g_guardTargetTypeThrowInfo);
					}
					if (index >= names.size())
					{
						reinterpret_cast<XferException *>(&indexRangeError)->XferException::XferException(0, 0);
						_CxxThrowException(&indexRangeError, &g_guardTargetTypeThrowInfo);
					}
					strcpy(name, names[index].c_str());
				}
				else
				{
					if (input->read(name, len) != len)
					{
						reinterpret_cast<XferException *>(&nameError)->XferException::XferException(1, 0);
						_CxxThrowException(&nameError, &g_guardTargetTypeThrowInfo);
					}
					name[len] = 0;
					std::string value(name);
					names.push_back(value);
				}
				if (type == 'BLOK')
					input->seek(4, File::CURRENT);
				if (type == 'BLOK' || !afterBlock)
					taggedIndent(output, blocks.size());
				if (type == 'BLOK')
				{
					taggedPrint(output, "<%s>\n", name);
					std::string value(name);
					blocks.push_back(value);
				}
				else
				{
					taggedPrint(output, "%s: ", name);
					afterBlock = TRUE;
				}
				break;
			}
			case 'EBLK':
			{
				if (blocks.empty())
				{
					reinterpret_cast<XferException *>(&blockError)->XferException::XferException(0, 0);
					_CxxThrowException(&blockError, &g_guardTargetTypeThrowInfo);
				}
				taggedIndent(output, blocks.size() - 1);
				taggedPrint(output, "</%s>\n", blocks.back().c_str());
				blocks.pop_back();
				break;
			}
			case 'astr':
			{
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				UnsignedInt len = 0;
				input->read(&len, 1);
				if (len == 0xff)
					input->read(&len, 4);
				AsciiString buffer;
				if (len != 0)
				{
					input->read(buffer.getBufferForRead(len), len);
					buffer.getBufferForRead(len)[len] = 0;
				}
				taggedPrint(output, "'%s' [ascii]\n", buffer.str());
				afterBlock = FALSE;
				break;
			}
			case 'bool':
			{
				Bool values;
				input->read(&values, 1);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%i [bool]\n", (Int)(UnsignedByte)values);
				afterBlock = FALSE;
				break;
			}
			case 'byte':
			{
				Byte values;
				input->read(&values, 1);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%i=0x%x [byte]\n", (Int)values, (Int)values);
				afterBlock = FALSE;
				break;
			}
			case 'enu1':
			{
				UnsignedInt values = 0;
				input->read(&values, 1);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%i [enum]\n", values);
				afterBlock = FALSE;
				break;
			}
			case 'enu2':
			{
				UnsignedInt values = 0;
				input->read(&values, 2);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%i [enum]\n", values);
				afterBlock = FALSE;
				break;
			}
			case 'enu3':
			{
				UnsignedInt values = 0;
				input->read(&values, 3);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%i [enum]\n", values);
				afterBlock = FALSE;
				break;
			}
			case 'enu4':
			{
				enumFour = 0;
				input->read(&enumFour, 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%i [enum]\n", enumFour);
				afterBlock = FALSE;
				break;
			}
			case 'ic2d':
			{
				Int values[2];
				input->read(&values[0], 4);
				input->read(&values[1], 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "x:%i,y:%i [icoord2d]\n", values[0], values[1]);
				afterBlock = FALSE;
				break;
			}
			case 'ic3d':
			{
				Int values[3];
				input->read(&values[0], 4);
				input->read(&values[1], 4);
				input->read(&values[2], 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "x:%i,y:%i,z:%i [icoord3d]\n", values[0], values[1], values[2]);
				afterBlock = FALSE;
				break;
			}
			case 'ir2d':
			{
				Int values[4];
				input->read(&values[0], 4);
				input->read(&values[1], 4);
				input->read(&values[2], 4);
				input->read(&values[3], 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "x:%i,y:%i to x:%i,y:%i [iregion2d]\n", values[0], values[1], values[2], values[3]);
				afterBlock = FALSE;
				break;
			}
			case 'ir3d':
			{
				Int values[6];
				input->read(&values[0], 4);
				input->read(&values[1], 4);
				input->read(&values[2], 4);
				input->read(&values[3], 4);
				input->read(&values[4], 4);
				input->read(&values[5], 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "x:%i,y:%i,z:%i to x:%i,y:%i,z:%i [iregion3d]\n", values[0], values[1], values[2], values[3], values[4], values[5]);
				afterBlock = FALSE;
				break;
			}
			case 'real':
			{
				Real values;
				input->read(&values, 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%1.6f (0x%08x) [float]\n", values, *(UnsignedInt *)&values);
				afterBlock = FALSE;
				break;
			}
			case 'rgbi':
			{
				Int values[4];
				input->read(&values[0], 4);
				input->read(&values[1], 4);
				input->read(&values[2], 4);
				input->read(&values[3], 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "r:%i,g:%i,b:%i,a:%i [irgba]\n", values[0], values[1], values[2], values[3]);
				afterBlock = FALSE;
				break;
			}
			case 'rgbr':
			{
				Real values[4];
				input->read(&values[0], 4);
				input->read(&values[1], 4);
				input->read(&values[2], 4);
				input->read(&values[3], 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "r:%1.3f,g:%1.3f,b:%1.3f,a:%1.3f (0xR:%08x,0xG:%08x,0xB:%08x,0xA:%08x) [rgba]\n",
					values[0], values[1], values[2], values[3], *(UnsignedInt *)&values[0], *(UnsignedInt *)&values[1], *(UnsignedInt *)&values[2], *(UnsignedInt *)&values[3]);
				afterBlock = FALSE;
				break;
			}
			case 'rnge':
			{
				Real values[2];
				input->read(&values[0], 4);
				input->read(&values[1], 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%1.6f to %1.6f (0x:%08x to 0x:%08x) [range]\n",
					values[0], values[1], *(UnsignedInt *)&values[0], *(UnsignedInt *)&values[1]);
				afterBlock = FALSE;
				break;
			}
			case 'shrt':
			{
				Short values;
				input->read(&values, 2);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%i=0x%x [short]\n", (Int)values, (Int)values);
				afterBlock = FALSE;
				break;
			}
			case 'ubyt':
			{
				UnsignedByte values;
				input->read(&values, 1);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%i=0x%x [ubyte]\n", (UnsignedInt)values, (UnsignedInt)values);
				afterBlock = FALSE;
				break;
			}
			case 'uint':
			{
				UnsignedInt values;
				input->read(&values, 4);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%u=0x%x [uint]\n", values, values);
				afterBlock = FALSE;
				break;
			}
			case 'usht':
			{
				UnsignedShort values;
				input->read(&values, 2);
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				taggedPrint(output, "%i=0x%x [ushort]\n", (UnsignedInt)values, (UnsignedInt)values);
				afterBlock = FALSE;
				break;
			}
			case 'ustr':
			{
				if (!afterBlock)
					taggedIndent(output, blocks.size());
				UnsignedInt len = 0;
				input->read(&len, 1);
				if (len == 0xff)
					input->read(&len, 4);
				UnicodeString buffer;
				if (len != 0)
				{
					input->read(reinterpret_cast<StringBase<unsigned short> *>(&buffer)->getBufferForRead(len), len * 2);
					reinterpret_cast<StringBase<unsigned short> *>(&buffer)->getBufferForRead(len)[len] = 0;
				}
				taggedPrint(output, "'%S' [unicode]\n", buffer.str());
				afterBlock = FALSE;
				break;
			}
			default:
			{
				reinterpret_cast<XferException *>(&typeError)->XferException::XferException(0, "Unknown data type ID 0x%08x", type);
				_CxxThrowException(&typeError, &g_guardTargetTypeThrowInfo);
			}
		}
	}
}
