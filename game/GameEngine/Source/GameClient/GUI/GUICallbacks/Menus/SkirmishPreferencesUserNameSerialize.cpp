// ?Rva0009FC90@Gen0009FC90Owner@@QAEXXZ
// ?Rva0009FC90@Gen0009FC90Owner@@QAEXXZ
// BFME UserNames-list serializer.  The write helper at 0x0009FEB0 and the
// insertion helper at 0x0009FDF0 both reach this body through the named
// incremental-link thunk.  The constructor vtable 0x010806B0 fixes the
// UserPreferences/list layout used here.

#define _STLP_NO_EXCEPTIONS 1

#include "../../../../../Include/Common/ScalarTypes.h"
#include "../../../../../Include/Common/ScalarTypes/WideChar.h"

// The shared empty UnicodeString payload, retail 0x0107388C
// (?BFMEEmptyUnicodeString@@3GB), and the wide separator this loop appends
// between user names, retail 0x010806D8 (no recorded name, so the address
// keeps it).
extern const unsigned short BFMEEmptyUnicodeString;
extern const WideChar g_Va010806D8[];

template <class T> struct StringInlineData
{
	unsigned short m_refCount;
	unsigned short m_reserved;
	unsigned short m_length;
	unsigned short m_pad;
	T m_text[1];
};

class AsciiString;
class UnicodeString;

template <class T> class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;

public:
	StringBase(void) : m_data(0) {}
	void concat(const T *text, int length);

private:
	StringBase(const T *text);
	StringBase(const StringBase<T> &other);
	~StringBase() { releaseBuffer(); }
public:
	void set(const StringBase<T> &other);
private:
	void releaseBuffer(void);

	StringInlineData<T> *m_data;
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString(const char *text) : StringBase<char>(text) {}
	AsciiString(const AsciiString &other) : StringBase<char>(other) {}
	~AsciiString() {}

	AsciiString &operator=(const AsciiString &other)
	{
		StringBase<char>::set(other);
		return *this;
	}
};

class UnicodeString : private StringBase<WideChar>
{
public:
	UnicodeString(void) : StringBase<WideChar>() {}
	UnicodeString(const UnicodeString &other)
		: StringBase<WideChar>(other) {}
	~UnicodeString() {}

	// Inline length read directly (avoids emitting a losing COMDAT for UnicodeString::getLength).
	__forceinline int getLength_Local(void) const
	{
		StringInlineData<WideChar> *data =
			m_data;
		return data ? data->m_length : 0;
	}

	const WideChar *str(void) const
	{
		StringInlineData<WideChar> *data =
			m_data;
		return data ? data->m_text : (const WideChar *)((const char *)&BFMEEmptyUnicodeString);
	}

	using StringBase<WideChar>::concat;
};

AsciiString UnicodeStringToQuotedPrintable(UnicodeString original);

extern "C" __declspec(dllimport) unsigned __cdecl wcslen(const WideChar *text);

struct PreferenceNode
{
	unsigned char m_pad[0x14];
	AsciiString m_value;
};

class PreferenceMap
{
public:
	AsciiString &operator[](const AsciiString &key);

private:
	PreferenceNode *m_end;
	unsigned char m_unreconstructed[8];
};

class UserPreferences : public PreferenceMap
{
public:
	virtual ~UserPreferences();
	virtual Bool load(AsciiString filename);
	virtual Bool write(void);

private:
	AsciiString m_filename;
};

struct UserNameNode
{
	UserNameNode *m_next;
	UserNameNode *m_prev;
	UnicodeString m_value;
};

struct UserNameList
{
	UserNameNode *m_end;
};

class Gen0009FC90Owner : public UserPreferences
{
public:
	void Rva0009FC90(void);

private:
	UserNameList m_userNames;
};

void Gen0009FC90Owner::Rva0009FC90(void)
{
	UserNameNode *it = m_userNames.m_end->m_next;
	UnicodeString names;

	while (it != m_userNames.m_end)
	{
		names.concat(it->m_value.str(), it->m_value.getLength_Local());

		const WideChar *comma = g_Va010806D8;
		names.concat(comma, wcslen(comma));
		it = it->m_next;
	}

	(*this)["UserNames"] = UnicodeStringToQuotedPrintable(names);
}

// retail 0x010806D8
extern const WideChar g_Va010806D8[2];
extern "C" const unsigned short __identifier("?g_Va010806D8@@3QBGB")[2] = { ',', 0 };
