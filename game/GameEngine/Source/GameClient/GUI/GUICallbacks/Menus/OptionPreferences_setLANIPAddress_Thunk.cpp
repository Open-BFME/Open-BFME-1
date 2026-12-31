// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// ?setLANIPAddress@OptionPreferences@@QAEXI@Z
//
// The unsigned LAN-IP overload is kept in a TU-local ABI view.  Its retail
// body formats the four octets in an AsciiString temporary, then assigns the
// result through the OptionPreferences map under the IPAddress key.

#include <map>

extern "C" int __cdecl memcmp(const void *buf1, const void *buf2, unsigned int count);
#pragma intrinsic(memcmp)

template <typename T> struct StringInlineData
{
	int m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	T m_text[1];
};

template <class T> class StringBase
{
	friend class AsciiString;

public:
	void set( const StringBase<T> &other );

private:
	StringBase() : m_data( 0 ) {}
	StringBase( const T *text );
	StringBase( const StringBase<T> &other );
	~StringBase() { releaseBuffer(); }
private:
	void releaseBuffer();

	StringInlineData<T> *m_data;
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString() : StringBase<char>() {}
	AsciiString( const char *text ) : StringBase<char>( text ) {}
	AsciiString( const AsciiString &other ) : StringBase<char>( other ) {}
	~AsciiString() {}

	void format( AsciiString format, ... );
	AsciiString &operator=( const AsciiString &other )
	{
		StringBase<char>::set( other );
		return *this;
	}

	int compare( const AsciiString &s ) const
	{
		int thatLen = s.m_data ? s.m_data->m_length : 0;
		const char *thatData = s.m_data ? &s.m_data->m_text[0] : (const char *)"";
		int thisLen = m_data ? m_data->m_length : 0;
		const char *thisData = m_data ? &m_data->m_text[0] : (const char *)"";
		int n = thisLen < thatLen ? thisLen : thatLen;
		int c = memcmp(thisData, thatData, n);
		return c != 0 ? c : thisLen - thatLen;
	}
};

namespace _STL
{
template <> struct less<AsciiString>
{
	bool operator()( const AsciiString &left, const AsciiString &right ) const
	{
		return left.compare( right ) < 0;
	}
};
}

typedef _STL::map<AsciiString, AsciiString, _STL::less<AsciiString>,
	_STL::allocator<_STL::pair<const AsciiString, AsciiString> > > PreferenceMap;

template AsciiString &PreferenceMap::operator[]( const AsciiString & );

class UserPreferences : public PreferenceMap
{
public:
	virtual ~UserPreferences();
};

class OptionPreferences : public UserPreferences
{
public:
	void setLANIPAddress( unsigned IP );
	void setOnlineIPAddress( unsigned IP );
};

void OptionPreferences::setLANIPAddress( unsigned IP )
{
	AsciiString tmp;
	tmp.format( AsciiString( "%d.%d.%d.%d" ), IP >> 24,
		((IP & 0xff0000) >> 16), ((IP & 0xff00) >> 8), (IP & 0xff) );
	AsciiString key( "IPAddress" );
	AsciiString &slot = (*this)[key];
	slot = tmp;
}

void OptionPreferences::setOnlineIPAddress( unsigned IP )
{
	AsciiString tmp;
	tmp.format( AsciiString( "%d.%d.%d.%d" ), IP >> 24,
		((IP & 0xff0000) >> 16), ((IP & 0xff00) >> 8), (IP & 0xff) );
	AsciiString key( "GameSpyIPAddress" );
	AsciiString &slot = (*this)[key];
	slot = tmp;
}
