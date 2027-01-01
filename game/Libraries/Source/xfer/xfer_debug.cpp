// cl: /DNDEBUG /MD /O2
// WorldBuilder places XferSaveAsText::XferRawBytes in xfer_debug.cpp.
// Retail table 0x01144538 ties the typed writers to that same receiver.
// See targets/game/reverse/identity_evidence/xfer-debug-writers.md.
#include <stdarg.h>
#include <string.h>

extern "C" __declspec(dllimport) int __cdecl _vsnprintf(char *, unsigned int,
	const char *, va_list);

struct BfmeByteValue
{
	unsigned char kind;
	unsigned char value;
};

struct BfmeAppendEntry
{
	unsigned char data[12];
};

class BfmeAppendSink
{
public:
	virtual void _slot00() = 0;
	virtual void _slot04() = 0;
	virtual void _slot08() = 0;
	virtual void _slot0c() = 0;
	virtual void append(const char *text, int length) = 0;
};

// Common view of the writer prefix. The private bases below share this
// layout while retaining each existing external symbol. They describe
// the same receiver, not distinct retail subclasses.
class BfmeAppendStream
{
public:
	unsigned char m_pad[4];
	bool m_pending;
	BfmeAppendSink *m_sink;
	BfmeAppendEntry *m_begin;
	BfmeAppendEntry *m_end;
};

// Retail 0x009D9110 (77 B): file-static of this writer TU that formats into a
// 1024-byte buffer and appends it. The sink arrives in ESI through VC7.1's private
// static convention; the format and its arguments stay on the stack.
static void rva009D9110(BfmeAppendSink *sink, const char *format, ...)
{
	char buffer[1024];
	va_list args;
	va_start(args, format);
	_vsnprintf(buffer, sizeof(buffer), format, args);
	va_end(args);
	sink->append(buffer, strlen(buffer));
}

// absent-from-retail: TU-local caller that keeps the static above alive.
void rva009D9110Caller(BfmeAppendSink *sink, int value)
{
	rva009D9110(sink, "%i", value);
}

extern "C" void __cdecl bfmeAppend(BfmeAppendStream *stream,
	const char *format, ...)
{
	char buffer[1024];

	if (format == 0)
	{
		int count = stream->m_end - stream->m_begin;
		for (int remaining = count; remaining != 0; --remaining)
			stream->m_sink->append("  ", 2);
	}
	else
	{
		va_list args;
		va_start(args, format);
		_vsnprintf(buffer, sizeof(buffer), format, args);
		va_end(args);

		int length = strlen(buffer);
		BfmeAppendSink *sink = stream->m_sink;
		sink->append(buffer, length);
	}
}

class XferSaveAsText : private BfmeAppendStream
{
public:
	XferSaveAsText *XferRawBytes(const void *data, unsigned int length);
};

XferSaveAsText *XferSaveAsText::XferRawBytes(const void *data, unsigned int length)
{
	if (length != 0 && data == 0)
		return this;

	if (m_pending)
	{
		bfmeAppend(this, "\n");
		m_pending = false;
	}

	if (length == 0)
	{
		bfmeAppend(this, 0);
		bfmeAppend(this, "--- 0 raw bytes\n");
		return this;
	}

	for (unsigned int row = 0; row < length; row += 16)
	{
		bfmeAppend(this, 0);
		bfmeAppend(this, "%04x", row);

		for (unsigned int col = 0; col < 16; ++col)
		{
			if ((col & 7) == 0)
				bfmeAppend(this, " ");

			if (col + row < length)
				bfmeAppend(this, " %02x", static_cast<unsigned int>(static_cast<const unsigned char *>(data)[col + row]));
			else
				bfmeAppend(this, "   ");
		}

		bfmeAppend(this, "  ");

		for (unsigned int col = 0; col < 16 && col + row < length; ++col)
		{
			unsigned char raw = static_cast<const unsigned char *>(data)[col + row];
			bfmeAppend(this, "%c",
				raw > 0x20 ? raw : '.');
		}

		bfmeAppend(this, "\n");
	}

	return this;
}

// Retail 0x009D9160 (26 B): a file-static indent writer that sends one tab per level to
// the stream's virtual write (slot +0x10). Every retail use is inlined (no direct caller),
// so it keeps an address-derived name; as a file-static it takes the level count in EAX
// and the stream in ESI, retail's private convention.
class Rva009D9160Stream
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void write(const char *text, int length);
};

// ?rva009D9160@@YAXHPAVRva009D9160Stream@@@Z
static __declspec(noinline) void rva009D9160(int levels, Rva009D9160Stream *stream)
{
	for (; levels != 0; --levels)
		stream->write("\t", 1);
}

// ?rva009D9160Caller@@YAXHPAVRva009D9160Stream@@@Z absent-from-retail TU-local caller that
// keeps the static above alive.
void rva009D9160Caller(int levels, Rva009D9160Stream *stream)
{
	rva009D9160(levels, stream);
}

// Slot 10
class Gen009D9360 : private BfmeAppendStream
{
public:
	Gen009D9360 *bfmeEmit(const BfmeByteValue *value);
};

Gen009D9360 *Gen009D9360::bfmeEmit(const BfmeByteValue *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "version: %i\n",
			static_cast<unsigned int>(value->value));
	m_pending = false;
	return this;
}

// Slot 11
class Gen009D93A0 : private BfmeAppendStream
{
public:
	Gen009D93A0 *bfmeEmit(const unsigned int *value);
};

Gen009D93A0 *Gen009D93A0::bfmeEmit(const unsigned int *value)
{
	if (!m_pending)
	{
		m_pending = true;
		bfmeAppend(this, 0);
	}
	bfmeAppend(this, "%s:", *value);
	return this;
}

// Retail 0x011442AC is an MSVC pooled string literal ("%i=0x%x [byte]\n"),
// suffix-shared with its neighbours, not a named global.
static const char kSignedByteFormat[] = "%i=0x%x [byte]\n";

// Slot 34
class Gen009D93E0 : private BfmeAppendStream
{
public:
	Gen009D93E0 *bfmeEmit(const signed char *value);
};

Gen009D93E0 *Gen009D93E0::bfmeEmit(const signed char *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	int widened = *value;
	bfmeAppend(this, kSignedByteFormat, widened, widened);
	m_pending = false;
	return this;
}

// Retail 0x011442BC is an MSVC pooled string literal ("%i=0x%x [ubyte]\n"),
// suffix-shared with its neighbours, not a named global.
static const char kUnsignedByteFormat[] = "%i=0x%x [ubyte]\n";

// Slot 33
class Gen009D9420 : private BfmeAppendStream
{
public:
	Gen009D9420 *bfmeEmit(const unsigned char *value);
};

Gen009D9420 *Gen009D9420::bfmeEmit(const unsigned char *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	unsigned int widened = *value;
	bfmeAppend(this, kUnsignedByteFormat, widened, widened);
	m_pending = false;
	return this;
}

// Slot 35
class Gen009D9460 : private BfmeAppendStream
{
public:
	Gen009D9460 *bfmeEmit(const unsigned char *value);
};

Gen009D9460 *Gen009D9460::bfmeEmit(const unsigned char *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "%i [bool]\n", static_cast<unsigned int>(*value));
	m_pending = false;
	return this;
}

// Slot 30
class Gen009D94A0 : private BfmeAppendStream
{
public:
	Gen009D94A0 *bfmeEmit(const int *value);
};

Gen009D94A0 *Gen009D94A0::bfmeEmit(const int *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	int widened = *value;
	bfmeAppend(this, "%i=0x%x [int]\n", widened, widened);
	m_pending = false;
	return this;
}

// Slot 28
class Gen009D94E0 : private BfmeAppendStream
{
public:
	Gen009D94E0 *bfmeEmit(const __int64 *value);
};

Gen009D94E0 *Gen009D94E0::bfmeEmit(const __int64 *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "%I64i=0x%I64x [int64]\n", *value, *value);
	m_pending = false;
	return this;
}

// Slot 29
class Gen009D9520 : private BfmeAppendStream
{
public:
	Gen009D9520 *bfmeEmit(const unsigned int *value);
};

Gen009D9520 *Gen009D9520::bfmeEmit(const unsigned int *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	unsigned int widened = *value;
	bfmeAppend(this, "%u=0x%x [uint]\n", widened, widened);
	m_pending = false;
	return this;
}

// Retail 0x01144314 is an MSVC pooled string literal ("%i=0x%x [short]\n"),
// suffix-shared with its neighbours, not a named global.
static const char kShortFormat[] = "%i=0x%x [short]\n";

// Slot 32
class Gen009D9560 : private BfmeAppendStream
{
public:
	Gen009D9560 *bfmeEmit(const short *value);
};

Gen009D9560 *Gen009D9560::bfmeEmit(const short *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	int widened = *value;
	bfmeAppend(this, kShortFormat, widened, widened);
	m_pending = false;
	return this;
}

// Retail 0x01144328 is an MSVC pooled string literal ("%i=0x%x [ushort]\n"),
// suffix-shared with its neighbours, not a named global.
static const char kUnsignedShortFormat[] = "%i=0x%x [ushort]\n";

// Slot 31
class Gen009D95A0 : private BfmeAppendStream
{
public:
	Gen009D95A0 *bfmeEmit(const unsigned short *value);
};

Gen009D95A0 *Gen009D95A0::bfmeEmit(const unsigned short *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	unsigned int widened = *value;
	bfmeAppend(this, kUnsignedShortFormat, widened, widened);
	m_pending = false;
	return this;
}

// Slot 27
class Gen009D95E0 : private BfmeAppendStream
{
public:
	Gen009D95E0 *bfmeEmit(const float *value);
};

Gen009D95E0 *Gen009D95E0::bfmeEmit(const float *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "%1.6f=%f\n", *value, *value);
	m_pending = false;
	return this;
}

// The format is retail's pooled .rdata literal at 0x01144348, passed inline.

struct BfmeCoord3D
{
	float x;
	float y;
	float z;
};

// Slot 24
class Gen009D9620 : private BfmeAppendStream
{
public:
	Gen009D9620 *bfmeEmit(const BfmeCoord3D *value);
};

Gen009D9620 *Gen009D9620::bfmeEmit(const BfmeCoord3D *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "x:%1.6f,y:%1.6f,z:%1.6f [coord3d]\n", value->x, value->y, value->z);
	m_pending = false;
	return this;
}

struct BfmeICoord3D
{
	int x;
	int y;
	int z;
};

// Slot 23
class Gen009D9670 : private BfmeAppendStream
{
public:
	Gen009D9670 *bfmeEmit(const BfmeICoord3D *value);
};

Gen009D9670 *Gen009D9670::bfmeEmit(const BfmeICoord3D *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "x:%i,y:%i,z:%i [icoord3d]\n", value->x, value->y, value->z);
	m_pending = false;
	return this;
}

struct BfmeRegion3D
{
	float x_min;
	float y_min;
	float z_min;
	float x_max;
	float y_max;
	float z_max;
};

// Slot 22
class Gen009D96B0 : private BfmeAppendStream
{
public:
	Gen009D96B0 *bfmeEmit(const BfmeRegion3D *value);
};

Gen009D96B0 *Gen009D96B0::bfmeEmit(const BfmeRegion3D *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "x:%1.6f,y:%1.6f,z:%1.6f to x:%1.6f,y:%1.6f,z:%1.6f [region3d]\n",
		value->x_min, value->y_min, value->z_min,
		value->x_max, value->y_max, value->z_max);
	m_pending = false;
	return this;
}

struct BfmeIRegion3D
{
	int x_min;
	int y_min;
	int z_min;
	int x_max;
	int y_max;
	int z_max;
};

// Slot 21
class Gen009D9710 : private BfmeAppendStream
{
public:
	Gen009D9710 *bfmeEmit(const BfmeIRegion3D *value);
};

Gen009D9710 *Gen009D9710::bfmeEmit(const BfmeIRegion3D *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "x:%i,y:%i,z:%i to x:%i,y:%i,z:%i [iregion3d]\n",
		value->x_min, value->y_min, value->z_min,
		value->x_max, value->y_max, value->z_max);
	m_pending = false;
	return this;
}

struct BfmeCoord2D
{
	float x;
	float y;
};

// Slot 20
class Gen009D9760 : private BfmeAppendStream
{
public:
	Gen009D9760 *bfmeEmit(const BfmeCoord2D *value);
};

Gen009D9760 *Gen009D9760::bfmeEmit(const BfmeCoord2D *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "x:%1.6f,y:%1.6f [coord2d]\n", value->x, value->y);
	m_pending = false;
	return this;
}

// Retail 0x01144414 is this literal itself ("x:%i,y:%i [icoord2d]\n"), not a global:
// the pool entry is what the push names.

struct BfmeICoord2D
{
	int x;
	int y;
};

// Slot 19
class Gen009D97A0 : private BfmeAppendStream
{
public:
	Gen009D97A0 *bfmeEmit(const BfmeICoord2D *value);
};

Gen009D97A0 *Gen009D97A0::bfmeEmit(const BfmeICoord2D *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "x:%i,y:%i [icoord2d]\n", value->x, value->y);
	m_pending = false;
	return this;
}

struct BfmeRegion2D
{
	float x_min;
	float y_min;
	float x_max;
	float y_max;
};

// Slot 18
class Gen009D97E0 : private BfmeAppendStream
{
public:
	Gen009D97E0 *bfmeEmit(const BfmeRegion2D *value);
};

Gen009D97E0 *Gen009D97E0::bfmeEmit(const BfmeRegion2D *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "x:%1.6f,y:%1.6f to x:%1.6f,y:%1.6f [region2d]\n",
		value->x_min, value->y_min, value->x_max, value->y_max);
	m_pending = false;
	return this;
}

struct BfmeIRegion2D
{
	int x_min;
	int y_min;
	int x_max;
	int y_max;
};

// Slot 17
class Gen009D9830 : private BfmeAppendStream
{
public:
	Gen009D9830 *bfmeEmit(const BfmeIRegion2D *value);
};

Gen009D9830 *Gen009D9830::bfmeEmit(const BfmeIRegion2D *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "x:%i,y:%i to x:%i,y:%i [iregion2d]\n",
		value->x_min, value->y_min, value->x_max, value->y_max);
	m_pending = false;
	return this;
}

struct BfmeRealRange
{
	float lo;
	float hi;
};

// Slot 16
class Gen009D9870 : private BfmeAppendStream
{
public:
	Gen009D9870 *bfmeEmit(const BfmeRealRange *value);
};

Gen009D9870 *Gen009D9870::bfmeEmit(const BfmeRealRange *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "%1.6f to %1.6f [range]\n", value->lo, value->hi);
	m_pending = false;
	return this;
}

// The format is retail's pooled .rdata literal at 0x01144498, passed inline.

struct BfmeRGBColor
{
	float r;
	float g;
	float b;
};

// Slot 15
class Gen009D98B0 : private BfmeAppendStream
{
public:
	Gen009D98B0 *bfmeEmit(const BfmeRGBColor *value);
};

Gen009D98B0 *Gen009D98B0::bfmeEmit(const BfmeRGBColor *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "r:%1.3f,g:%1.3f,b:%1.3f [rgb]\n", value->r, value->g, value->b);
	m_pending = false;
	return this;
}

struct BfmeRGBAColorReal
{
	float r;
	float g;
	float b;
	float a;
};

// Slot 14
class Gen009D9900 : private BfmeAppendStream
{
public:
	Gen009D9900 *bfmeEmit(const BfmeRGBAColorReal *value);
};

Gen009D9900 *Gen009D9900::bfmeEmit(const BfmeRGBAColorReal *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "r:%1.3f,g:%1.3f,b:%1.3f,a:%1.3f [rgba]\n",
		value->r, value->g, value->b, value->a);
	m_pending = false;
	return this;
}

struct BfmeRGBAColorInt
{
	int r;
	int g;
	int b;
	int a;
};

// Slot 13
class Gen009D9950 : private BfmeAppendStream
{
public:
	Gen009D9950 *bfmeEmit(const BfmeRGBAColorInt *value);
};

Gen009D9950 *Gen009D9950::bfmeEmit(const BfmeRGBAColorInt *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	bfmeAppend(this, "r:%i,g:%i,b:%i,a:%i [irgba]\n",
		value->r, value->g, value->b, value->a);
	m_pending = false;
	return this;
}

// Retail pushes the two format literals straight out of .rdata: 0x01144508 is
// "%i" (every width branch) and 0x01144500 is " [%s]" (ahead of the label).
// Neither VA has a datum row or a pin, so they are written as the literals
// they are; the byte check masks the pushed address and the string-ref check
// verifies the contents.
static const char g_bfmeRva01144508HexFormat[] = "%i";
static const char g_bfmeRva01144500LabelFormat[] = " [%s]";

// Slot 36
class Gen009D9990 : private BfmeAppendStream
{
public:
	Gen009D9990 *bfmeEmit(const char *label, const void *value, unsigned int width);
};

Gen009D9990 *Gen009D9990::bfmeEmit(const char *label, const void *value, unsigned int width)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	switch (width)
	{
	case 1:
		bfmeAppend(this, g_bfmeRva01144508HexFormat, *static_cast<const unsigned char *>(value));
		break;
	case 2:
		bfmeAppend(this, g_bfmeRva01144508HexFormat, *static_cast<const unsigned short *>(value));
		break;
	case 3:
		bfmeAppend(this, g_bfmeRva01144508HexFormat, *static_cast<const unsigned int *>(value) & 0xffffff);
		break;
	case 4:
		bfmeAppend(this, g_bfmeRva01144508HexFormat, *static_cast<const unsigned int *>(value));
		break;
	}
	bfmeAppend(this, g_bfmeRva01144500LabelFormat, label);
	bfmeAppend(this, "\n");
	m_pending = false;
	return this;
}

extern const char g_bfmeEmptyAscii[];

struct BfmeAsciiString
{
	const char *storage;
};

// Slot 26
class Gen009D9A30 : private BfmeAppendStream
{
public:
	Gen009D9A30 *bfmeEmit(BfmeAsciiString *value);
};

Gen009D9A30 *Gen009D9A30::bfmeEmit(BfmeAsciiString *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	const char *text = value->storage ? value->storage + 8 : g_bfmeEmptyAscii;
	bfmeAppend(this, "'%s' [ascii]\n", text);
	m_pending = false;
	return this;
}

struct BfmeUnicodeString
{
	const unsigned short *storage;
};

// Slot 25
class Gen009D9A80 : private BfmeAppendStream
{
public:
	Gen009D9A80 *bfmeEmit(BfmeUnicodeString *value);
};

Gen009D9A80 *Gen009D9A80::bfmeEmit(BfmeUnicodeString *value)
{
	if (!m_pending)
		bfmeAppend(this, 0);
	const unsigned short *text = value->storage
		? value->storage + 4
		: reinterpret_cast<const unsigned short *>(L"");
	bfmeAppend(this, "%'%S' [unicode]\n", text);
	m_pending = false;
	return this;
}
