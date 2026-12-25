// cl: /DNDEBUG /MD /EHsc

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/wwstring.h
class StringClass
{
	friend void *forceStringClassStore_Length();
	struct HEADER
	{
		int allocated_length;
		int length;
	};

	char *m_Buffer;
	static char *m_EmptyString;

	void Store_Length(int length);

	HEADER *Get_Header(void) const
	{
		return reinterpret_cast<HEADER *>(((char *)m_Buffer) - sizeof(StringClass::HEADER));
	}
};

// ?Store_Length@StringClass@@AAEXH@Z
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in BfmeThreeHundredThirtyEight.cpp,
// DX8WrapperApplyDefaultState.cpp,
// DX8Wrapper_Enumerate_Devices.cpp,
// others.
inline __declspec(noinline) void StringClass::Store_Length(int length)
{
	if (m_Buffer != m_EmptyString) {
		HEADER *header = Get_Header();
		header->length = length;
	}
}

// ?forceStringClassStore_Length@@YAPAXXZ absent-from-retail
void *forceStringClassStore_Length()
{
	void (StringClass::*function)(int length) = &StringClass::Store_Length;
	return *(void **)&function;
}
