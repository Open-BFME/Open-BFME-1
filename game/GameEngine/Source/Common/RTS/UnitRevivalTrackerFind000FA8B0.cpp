// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Hero revival list lookup at 0x000FA8B0.  Returns the index of the first
// revival entry whose template name equals the given thing's name and, unless
// the requested index is -1, whose +0x3C key equals it; -1 when there is none.
// The 96-byte entry is the one built at 0x000FA1B0.  Three callers read the
// result (0x00164483, 0x0029C3B7, 0x0029E774).

extern "C" int memcmp(const void *, const void *, unsigned int);
#pragma intrinsic(memcmp)

extern const char g_bfmeEmptyAscii[];	// retail 0x0107388B (data_rows)

struct Rva000FA8B0StringData
{
	int m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	char m_data[1];
};

// The one-pointer string the entry and the template hold.  Retail reads the
// looked-up name once and keeps that pointer over the loop.
struct Rva000FA8B0String
{
	const Rva000FA8B0StringData *m_data;

	int getLength() const { return m_data ? m_data->m_length : 0; }
	const char *str() const { return m_data ? m_data->m_data : g_bfmeEmptyAscii; }

	int compare(const Rva000FA8B0String &other) const
	{
		int otherLength = other.getLength();
		const char *otherData = other.str();
		int thisLength = getLength();
		const char *thisData = str();
		int length = thisLength < otherLength ? thisLength : otherLength;
		int result = memcmp(thisData, otherData, length);
		if (result != 0)
			return result;
		return thisLength - otherLength;
	}
};

class ThingTemplate
{
public:
	char m_prefix00[0x20];
	Rva000FA8B0String m_value20;
};

struct Rva000FA8B0Entry
{
	Rva000FA8B0String m_value00;
	char m_prefix04[0x3c - sizeof(Rva000FA8B0String)];
	int m_key;
	char m_prefix40[0x20];
};

class Rva000FA8B0
{
public:
	int findBuildIndex(const ThingTemplate *thing, int requestedIndex);

private:
	void *m_vtable;
	Rva000FA8B0Entry *m_begin;
	Rva000FA8B0Entry *m_end;
};

int Rva000FA8B0::findBuildIndex(const ThingTemplate *thing, int requestedIndex)
{
	int index = 0;
	Rva000FA8B0Entry *entry = m_begin;
	Rva000FA8B0Entry *end = m_end;
	while (entry != end)
	{
		Rva000FA8B0String name = thing->m_value20;
		if (entry->m_value00.compare(name) == 0)
		{
			if (requestedIndex == -1 || requestedIndex == entry->m_key)
				return index;
		}
		++index;
		++entry;
	}
	return -1;
}
