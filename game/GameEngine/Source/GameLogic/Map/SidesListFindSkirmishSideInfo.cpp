// cl: /DNDEBUG /MD /EHsc

#include <string.h>

#pragma intrinsic(memcmp)

struct BfmeAsciiStringHeader
{
	int references;
	unsigned short length;
	unsigned short capacity;
	char data[1];
};

class BfmeStringPresenceValue;

class AsciiString
{
	friend class BfmeStringPresenceValue;

	private:
	BfmeAsciiStringHeader *m_data;

public:
protected:
	void releaseBuffer(void);
public:

	~AsciiString(void)
	{
		releaseBuffer();
	}
};

// Retail calls StringBase<char>::releaseBuffer 0x00887940 for this destructor.
#pragma comment(linker, "/alternatename:??1BfmeStringPresenceValue@@QAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Same body, StringBase<char>::releaseBuffer 0x00887940.
#pragma comment(linker, "/alternatename:?releaseBuffer@AsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// ILT 0x0002FF6D leads to Dict::getAsciiString at 0x00068580.
#pragma comment(linker, "/alternatename:?getAsciiString@BfmeStringPresenceDict@@QBE?AVBfmeStringPresenceValue@@HPA_N@Z=?getAsciiString@Dict@@QBE?AVAsciiString@@W4NameKeyType@@PA_N@Z")
// ILT 0x00009304 leads to StaticNameKey::key at 0x00090290.
#pragma comment(linker, "/alternatename:?key@StaticNameKey@@QBEHXZ=?key@StaticNameKey@@QBE?AW4NameKeyType@@XZ")
class BfmeStringPresenceValue
{
private:
	BfmeAsciiStringHeader *m_data;

public:
	~BfmeStringPresenceValue(void);

	int compare(const AsciiString &other) const
	{
		int otherLength = other.m_data ? other.m_data->length : 0;
		const char *otherData = other.m_data ? other.m_data->data : "";
		int thisLength = m_data ? m_data->length : 0;
		const char *thisData = m_data ? m_data->data : "";
		int count = thisLength < otherLength ? thisLength : otherLength;
		int result = memcmp(thisData, otherData, count);
		if (result != 0)
			return result;
		return thisLength - otherLength;
	}

	bool operator==(const AsciiString &other) const
	{
		return compare(other) == 0;
	}
};

// 0x012A7918 is retail's ?TheKey_playerName@@3VStaticNameKey@@B: the const
// StaticNameKey global, so its value is read through the const accessor
// ?key@StaticNameKey@@QBEHXZ (pinned at the retail ILT 0x00009304).
class StaticNameKey
{
public:
	int key(void) const;
};

class BfmeStringPresenceDict
{
private:
	char m_data[0x14];

public:
	BfmeStringPresenceValue getAsciiString(int key, bool *exists) const;
};

extern const StaticNameKey TheKey_playerName;

class SidesInfo
{
	public:
	char m_prefix[4];
	BfmeStringPresenceDict m_dict;
};

class SidesList
{
public:
	SidesInfo *findSkirmishSideInfo(AsciiString name, int *index = 0);

private:
	char m_prefix[0x32c];
	int m_numSkirmishSides;
	SidesInfo m_skirmishSides[1];
};

// The caller at 0x00196631 reaches this body through ParseTeamsDataChunk.
// The loop uses the SidesList count at +0x32c and records at +0x334.
SidesInfo *SidesList::findSkirmishSideInfo(AsciiString name, int *index)
{
	for (int i = 0; i < m_numSkirmishSides; ++i)
	{
		if (m_skirmishSides[i].m_dict.getAsciiString(TheKey_playerName.key(), 0) == name)
		{
			if (index)
				*index = i;
			return &m_skirmishSides[i];
		}
	}
	return 0;
}
