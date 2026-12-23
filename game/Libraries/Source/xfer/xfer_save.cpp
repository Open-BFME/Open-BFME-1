// cl: /DNDEBUG /MD /O2
// Save-side stream transfer and block finalization recovered under their
// reciprocal WorldBuilder TU.

class XferException
{
public:
	XferException(int tag, const char *format, ...);
	XferException(const XferException &that);
	~XferException(void);
	char *text;
	int tag;
};

// Retail pushes the ThrowInfo 0x011DFE5C, which the data ledger owns as
// g_guardTargetTypeThrowInfo; `throw XferException` would reference a fresh
// __TI1 COMDAT that the DIR32 gate refuses.  So each site constructs the
// exception in place and calls the throw helper, as in GameLogicDoXfer.cpp.
extern int g_guardTargetTypeThrowInfo;
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);

struct XferErrorStorage
{
	char *text;
	int tag;
};

__forceinline void throwStreamError()
{
	XferErrorStorage error;
	((XferException *)&error)->XferException::XferException(1, 0);
	_CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
}

class BfmeByteStream
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual int write(const void *buffer, int size);
	virtual int skip(int count, int flag);
};

class BfmePositionVector
{
public:
	int *m_begin;
	int *m_end;
	int *m_capacity;

	int &back()
	{
		return m_end[-1];
	}

	void pop_back()
	{
		--m_end;
	}
};

// The hash map from an interned string to the offset it was written at, embedded
// at XferSave+0x2C.  Its three members are matched in their own files
// (Gen009D76F0Evaluate.cpp, Gen009D7D30.cpp and SelfPairReturners.cpp); the
// copies here claim no rows.  They have to be visible to rva009D7DE0: retail
// keeps the string and the found entry in registers across these calls, which
// the compiler only does when it sees that the key's address does not escape.
struct StringOffsetNode
{
	StringOffsetNode *m_next;
	const char *m_key;
	int m_offset;
};

struct StringOffsetBuckets
{
	StringOffsetNode **m_begin;
	StringOffsetNode **m_end;

	unsigned int size() const { return static_cast<unsigned int>(m_end - m_begin); }
	StringOffsetNode *&operator[](unsigned int index) { return m_begin[index]; }
};

struct StringOffsetPair
{
	const char *m_key;
	int m_offset;
};

struct SelfPair
{
	SelfPair(void *value, void *owner) : m_value(value), m_owner(owner) {}
	void *m_value;
	void *m_owner;
};

class Gen009D76F0
{
public:
	__declspec(noinline) void *evaluate(void *argument)
	{
		const char *const &key = *static_cast<const char **>(argument);
		Gen009D76F0 *table = this;
		unsigned int bucket = hashText(key) % table->m_buckets.size();
		StringOffsetNode *node;
		for (node = table->m_buckets[bucket]; node != 0 && node->m_key != key; node = node->m_next)
		{
		}
		return node;
	}

	StringOffsetPair *bfmeInsert(const StringOffsetPair *value);

	__declspec(noinline) void *bfmeAt(void **key)
	{
		void *found = evaluate(key);
		if (found == 0)
		{
			StringOffsetPair entry;
			entry.m_key = static_cast<const char *>(*key);
			entry.m_offset = 0;
			return &bfmeInsert(&entry)->m_offset;
		}
		return &static_cast<StringOffsetNode *>(found)->m_offset;
	}

	int size() const { return m_count; }

private:
	static unsigned int hashText(const char *text)
	{
		unsigned int value = 0;
		char ch = *text;
		if (ch != 0)
		{
			do
			{
				value = value * 5 + static_cast<signed char>(ch);
				ch = *++text;
			}
			while (ch != 0);
		}
		return value;
	}

	int m_unmodelled00;
	StringOffsetBuckets m_buckets;			// +0x04
	int m_unmodelled0C;
	int m_count;							// +0x10
};

class Rva009D7A40Maker : public Gen009D76F0
{
public:
	__declspec(noinline) SelfPair make(void *argument)
	{
		return SelfPair(evaluate(argument), this);
	}
};

// An interned string: one pointer to its shared text.
struct XferReservedTag
{
	char *m_text;
};

class XferSave
{
public:
	virtual void XferEnum(void *context, const void *bytes, unsigned int count);
	virtual void endBlock();
	virtual XferSave &rva009D7DE0(XferReservedTag &str);

private:
	BfmeByteStream * volatile m_stream;
	bool m_flag;
	unsigned char m_pad09[3];
	BfmePositionVector m_positions;
	unsigned char m_unmodelled18[0x10];
	int m_stringBase;						// +0x28
	Rva009D7A40Maker m_strings;				// +0x2C
};

void XferSave::XferEnum(void *context, const void *bytes, unsigned int count)
{
	if (m_stream == 0)
		return;

	register const void *block = bytes;
	register unsigned int n = count;
	if (n != 0 && block == 0)
		return;

	if (m_flag && context != 0)
	{
		if (m_stream->write(&context, 4) != 4)
		{
			throwStreamError();
		}
	}

	if (n != 0)
	{
		if (m_stream->write(block, static_cast<int>(n)) != static_cast<int>(n))
		{
			throwStreamError();
		}
	}
}

void XferSave::endBlock()
{
	if (m_stream == 0)
		return;
	if (m_positions.m_begin == m_positions.m_end)
		return;

	if (m_flag)
	{
		int marker = 0x45424c4b;
		if (m_stream->write(&marker, 4) != 4)
		{
			throwStreamError();
		}
	}

	int blockSize = m_positions.back();
	m_positions.pop_back();

	int position = m_stream->skip(0, 1);
	if (position == -1)
	{
		throwStreamError();
	}

	if (m_stream->skip(blockSize, 0) != blockSize)
	{
		throwStreamError();
	}

	if (m_stream->write(&position, 4) != 4)
	{
		throwStreamError();
	}

	if (m_stream->skip(position, 0) != position)
	{
		throwStreamError();
	}
}

extern "C" unsigned int __cdecl strlen(const char *);
#pragma intrinsic(strlen)

// Retail 0x009D7DE0, 438 bytes: the interned string writer.  With a stream and
// the tagged flag set, a non-empty string follows the 'RCSD' marker either as
// 0xFF plus the offset already recorded for it, or as a length byte of at most
// 254 and its characters; its offset is recorded then.  Open-BFME-2 has the
// same body at 0x0060CE41 (XferSave.cpp).  The method name is not recorded.
XferSave &XferSave::rva009D7DE0(XferReservedTag &str)
{
	if (m_stream == 0)
		return *this;

	if (m_flag && str.m_text != 0 && *str.m_text != 0)
	{
		int marker = 0x44534352;
		if (m_stream->write(&marker, 4) != 4)
			throwStreamError();

		char *text = str.m_text;
		SelfPair found = m_strings.make(&text);
		StringOffsetNode *node = static_cast<StringOffsetNode *>(found.m_value);
		if (node != 0)
		{
			unsigned char escape = 0xFF;
			if (m_stream->write(&escape, 1) != 1)
				throwStreamError();
			if (m_stream->write(&node->m_offset, 4) != 4)
				throwStreamError();
		}
		else
		{
			unsigned int length = strlen(text);
			if (length > 0xFE)
				length = 0xFE;
			if (m_stream->write(&length, 1) != 1)
				throwStreamError();
			if (m_stream->write(text, length) != static_cast<int>(length))
				throwStreamError();

			int count = m_strings.size();
			int base = m_stringBase;
			*static_cast<int *>(m_strings.bfmeAt(reinterpret_cast<void **>(&text))) = base + count;
		}
	}
	return *this;
}
