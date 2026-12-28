// cl: /DNDEBUG /MD /EHsc
// Retail RVA 0x00452000, 220 bytes.
// The ILT at 0x000036BB and AptMapPreviewSetMapDescription.cpp identify this
// getter as the MapMetaData map.str description first-line accessor.

#include "../../Include/Common/ScalarTypes/WideChar.h"

extern const unsigned short BFMEEmptyUnicodeString;

template <typename T> class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;
	friend int unicodeGetLength(const UnicodeString &s);

private:
	struct Header
	{
		int m_refCount;
		unsigned short m_length;
		unsigned short m_capacity;
		T m_text[1];
	};

	StringBase();
	StringBase(const StringBase<T> &other);
	StringBase(const StringBase<T> &other, int start, int length);
	~StringBase() { releaseBuffer(); }
private:
	void releaseBuffer();
public:
	void set(const StringBase<T> &other);
private:

	Header *m_data;
};

class UnicodeString : private StringBase<WideChar>
{
public:
	UnicodeString() : StringBase<WideChar>() {}
	UnicodeString(const UnicodeString &other)
		: StringBase<WideChar>(other) {}
	UnicodeString(const UnicodeString &other, int start, int length)
		: StringBase<WideChar>(other, start, length) {}
	~UnicodeString() {}

	friend int unicodeGetLength(const UnicodeString &s);

	const WideChar *str() const
	{
		return m_data ? m_data->m_text : &BFMEEmptyUnicodeString;
	}

	void set(const UnicodeString &other)
	{
		StringBase<WideChar>::set(other);
	}
};

static __forceinline int unicodeGetLength(const UnicodeString &s)
{
	return s.m_data ? s.m_data->m_length : 0;
}

class MapMetaData
{
public:
	UnicodeString getDescription();
	UnicodeString bfme_getDescriptionFirstLine();
};

UnicodeString MapMetaData::bfme_getDescriptionFirstLine()
{
	UnicodeString description = getDescription();
	const WideChar *text = description.str();
	const WideChar *end = text + unicodeGetLength(description);
	while (text != end)
	{
		if (*text == 10)
			goto found;
		++text;
	}
	goto done;

found:
	{
		UnicodeString result(description, 0, (int)(text - description.str()));
		description.set(result);
	}

done:
	return description;
}
