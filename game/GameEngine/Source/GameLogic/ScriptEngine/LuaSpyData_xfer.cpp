// LuaSpyData xfer body, retail RVA 0x002E22F0.
// Class name: slot 2 of vtable 0x010BA790 returns "LuaSpyData"; slot 3 is this body.
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /D_STLP_NO_EXCEPTIONS
// stlport
#include <list>
#include <vector>
#include "ascii_string.h"
#include "../../../../Libraries/Source/xfer/xfer.h"
#include "Common/NameKeyType.h"

AsciiString KEYNAME(NameKeyType key);

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};

extern NameKeyGenerator *TheNameKeyGenerator;

// ILT 0x0000FFE2: transfers a std::list<int>.
class BfmeSeedTarget;
void bfmeHandOver_0000FFE2(BfmeSeedTarget *target, void *item);

// Two name keys and a list of ints, 12 bytes. The type has no recorded name;
// 0x002E1520 is its element copy.
struct Rva002E1520Record
{
	__forceinline Rva002E1520Record(NameKeyType first, NameKeyType second)
		: m_first(first), m_second(second)
	{
	}

	NameKeyType m_first;
	NameKeyType m_second;
	_STL::list<int> m_list;
};

// The element copy at 0x002E1520 under its address-derived name; the thunk table
// contradicts _STL::_Construct for this element. The body is visible because the
// compiler has to see that it keeps no address.
struct Elem12;
inline __declspec(noinline) void gen002E1520(Elem12 *destination, const Elem12 *source)
{
	new (destination) Rva002E1520Record(*(const Rva002E1520Record *)source);
}

namespace _STL
{
template <>
inline void _Construct(Rva002E1520Record *destination, const Rva002E1520Record &source)
{
	gen002E1520((Elem12 *)destination, (const Elem12 *)&source);
}
}

// Current version and oldest readable version.
struct LuaSpyVersion : Xfer::Version
{
	LuaSpyVersion(unsigned char current, unsigned char oldest)
	{
		data[0] = current;
		data[1] = oldest;
	}
};

class LuaSpyData
{
public:
	virtual ~LuaSpyData();
	virtual void slot04();
	virtual const char *getName();
	virtual void rva002E22F0(Xfer *xfer);

private:
	__forceinline void addRecord(NameKeyGenerator *names, const AsciiString &first, const AsciiString &second)
	{
		// The second string is read before the first key is made.
		const char *secondText = second.str();
		NameKeyType firstKey = names->nameToKey(first.str());
		NameKeyType secondKey = names->nameToKey(secondText);
		m_records.push_back(Rva002E1520Record(firstKey, secondKey));
	}

	_STL::vector<Rva002E1520Record> m_records;
};

// ?rva002E22F0@LuaSpyData@@UAEXPAVXfer@@@Z
void LuaSpyData::rva002E22F0(Xfer *xfer)
{
	{
		LuaSpyVersion version(1, 1);
		*xfer == version;
	}

	int count = m_records.size();
	*xfer == count;
	m_records.reserve(count);

	for (int i = 0; i < count; ++i)
	{
		AsciiString first;
		AsciiString second;
		if (xfer->IsStoring())
		{
			Rva002E1520Record &record = m_records.begin()[i];
			first = KEYNAME(record.m_first);
			second = KEYNAME(record.m_second);
			*xfer == first;
			*xfer == second;
			bfmeHandOver_0000FFE2((BfmeSeedTarget *)xfer, &record.m_list);
		}
		else if (xfer->IsLoading())
		{
			*xfer == first;
			*xfer == second;
			addRecord(TheNameKeyGenerator, first, second);
			_STL::list<int> &list = m_records.back().m_list;
			list.clear();
			bfmeHandOver_0000FFE2((BfmeSeedTarget *)xfer, &list);
		}
	}
}
