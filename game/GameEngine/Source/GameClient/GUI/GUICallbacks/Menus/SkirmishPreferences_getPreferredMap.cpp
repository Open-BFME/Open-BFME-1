// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// SkirmishPreferences::getPreferredMap at retail RVA 0x0009E470, 377B (ZH
// SkirmishGameOptionsMenu.cpp). Three levers made it exact (docs/shape_levers.md):
// find() carries throw() so the "Map" temporary needs no EH state around the
// lookup; the by-value strings use the StringInline shape (inline forwarders to
// StringBase<char>) so the QuotedPrintable temporary is built in place; and the
// tail is the ZH one -- isEmpty tests the 16-bit length at +4 of the data block,
// then isValidMap(ret, TRUE) decides the getDefaultMap(TRUE) fallback (TRUE lives
// in ebx for both calls, hence push ebx).
// Same shape as the ZH source (inputs/reference/.../LanLobbyMenu.cpp:160), but the
// retail callee list has no isValidMap call, so BFME dropped that guard:
// only the "not found" and "empty after decode" branches fall back to
// getDefaultMap(TRUE). Model follows the minimal-shim style proven for
// game/GameEngine/Source/Common/Gen_0009E3D0_SkirmishPreferences_getPreferredColor.cpp.

template <typename T> struct StringInlineData
{
	unsigned short m_refCount;
	unsigned short m_reserved;
	unsigned short m_length;	// +4: the word retail tests in isEmpty
	unsigned short m_pad;
	T m_text[1];
};

template <typename T> class StringBase
{
	friend class AsciiString;
private:
	StringBase() : m_data( 0 ) {}
	StringBase( const T *text );
	StringBase( const StringBase<T> &other );
	// Inline, as the canonical StringBase declares it: retail's AsciiString
	// scope exits call StringBase<char>::releaseBuffer (0x00887940) directly.
	~StringBase() { releaseBuffer(); }
public:
	void set( const StringBase<T> &src );
private:
public:
	void trim();	// 0x00888CA0
private:
	void releaseBuffer();
	StringInlineData<T> *m_data;
};

// inputs/reference/shims/stringinline/StringInline.h shape: by-value temporaries are
// built in place only when the copy ctor and dtor are INLINE forwarders to the
// StringBase<char> that owns the out-of-line bodies.
class AsciiString : private StringBase<char>
{
public:
	AsciiString() : StringBase<char>() {}
	AsciiString( const char *text ) : StringBase<char>( text ) {}
	AsciiString( const AsciiString &other ) : StringBase<char>( other ) {}
	~AsciiString() {}

	// Inline forwarder: retail's three assignments (0x0009E470
	// +0x7b/+0xc9/+0x130) call StringBase<char>::set (0x00887C90) directly.
	AsciiString &operator=( const AsciiString &other )
	{
		StringBase<char>::set( other );
		return *this;
	}

	bool isEmpty() const
	{
		return m_data == 0 || m_data->m_length == 0;
	}

	// Retail calls StringBase<char>::trim (0x00888CA0) directly.
	using StringBase<char>::trim;

	const char *str() const
	{
		return m_data ? m_data->m_text : "";
	}
};

AsciiString QuotedPrintableToAsciiString(AsciiString original);
AsciiString getDefaultMap(bool useIfNotFound);
bool isValidMap(AsciiString map, bool flag);   // by value + a zero flag, returns al

struct PreferenceNode
{
	char m_pad[0x14];
	AsciiString m_value;
};

class PreferenceMap
{
public:
	PreferenceNode *find(const AsciiString &) const throw();
	PreferenceNode *end() const
	{
		return m_end;
	}

private:
	PreferenceNode *m_end;
};

class UserPreferences : public PreferenceMap
{
public:
	virtual ~UserPreferences();
};

class SkirmishPreferences : public UserPreferences
{
public:
	AsciiString getPreferredMap(void);
};

// ?getPreferredMap@SkirmishPreferences@@QAE?AVAsciiString@@XZ
AsciiString SkirmishPreferences::getPreferredMap(void)
{
	AsciiString ret;
	PreferenceNode *it = find("Map");
	if (it == end())
	{
		ret = getDefaultMap(true);
		return ret;
	}

	ret = QuotedPrintableToAsciiString(it->m_value);
	ret.trim();
	if (!ret.isEmpty() && isValidMap(ret, true))
		return ret;

	ret = getDefaultMap(true);
	return ret;
}
