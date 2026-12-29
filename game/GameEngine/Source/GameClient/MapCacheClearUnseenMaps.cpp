// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// MapCache::clearUnseenMaps, retail 0x00456920, 290 bytes.
//
// MapCache::loadUserMaps calls this standalone entry after rebuilding its
// per-directory seen set.  The by-value directory parameter, m_seen at +0x0c,
// and the map erase traversal reproduce the original MapUtil.cpp algorithm.
// The older claim at 0x004578EB is an interior continuation of loadUserMaps,
// not a function entry; it has no prologue and shares that caller's EBP frame.

#include <map>
#include <string.h>

#include "../../Include/Common/ScalarTypes.h"



template <typename T>
class StringBase
{
	friend class AsciiString;

private:
	StringBase() {}
	StringBase(const StringBase<T> &other);
	void releaseBuffer();
	~StringBase() { releaseBuffer(); }
	struct Data
	{
		Int m_refCount;
		UnsignedShort m_length;
		UnsignedShort m_capacity;
		T m_text[1];
	};

	Data *m_data;

public:
	void toLower();
	Bool startsWithNoCase(const T *text, Int length) const;
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString() {}
	AsciiString(const AsciiString &other) : StringBase<char>(other) {}
	~AsciiString() {}

	void toLower()
	{
		((StringBase<char> *)this)->StringBase<char>::toLower();
	}

	const char *str() const
	{
		return m_data ? &m_data->m_text[0] : "";
	}

	Bool startsWithNoCase(const char *text) const
	{
		return ((const StringBase<char> *)this)->startsWithNoCase(
			text, text ? strlen(text) : 0);
	}
};

inline Bool operator<(const AsciiString &left, const AsciiString &right)
{
	return strcmp(left.str(), right.str()) < 0;
}

// MapMetaData_dtor.cpp proves this layout: 0xFC bytes, so a map node is 0x110
// bytes, the size retail allocates at 0x00078F03.  Nodes over 128 bytes go
// through operator delete, which is what the erase bodies here must call.
class MapMetaData
{
public:
	~MapMetaData();

private:
	char m_opaque[0xFC];
};

class MapCache : public std::map<AsciiString, MapMetaData>
{
private:
	Bool clearUnseenMaps(AsciiString dirName);
	std::map<AsciiString, Bool> m_seen;
};

// ?clearUnseenMaps@MapCache@@AAE_NVAsciiString@@@Z
Bool MapCache::clearUnseenMaps(AsciiString dirName)
{
	dirName.StringBase<char>::toLower();
	Bool erasedSomething = false;
	std::map<AsciiString, Bool>::iterator it = m_seen.begin();
	while (it != m_seen.end())
	{
		AsciiString mapName = it->first;
		if (!it->second && mapName.startsWithNoCase(dirName.str()))
		{
			erase(mapName);
			erasedSomething = true;
		}
		++it;
	}
	return erasedSomething;
}

// MapCache's destructor and cache reload reach the tree destructor (0x00078DF0)
// and clear (0x00078D20) of this map; keep both emitted beside the erase bodies.
typedef std::map<AsciiString, MapMetaData> MapCacheTreeMap;
// ?forceMapCacheTreeBodies@@YAXPAV?$map@VAsciiString@@VMapMetaData@@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@VMapMetaData@@@_STL@@@4@@_STL@@@Z absent-from-retail
void forceMapCacheTreeBodies(MapCacheTreeMap *maps)
{
	maps->clear();
	maps->~MapCacheTreeMap();
}
