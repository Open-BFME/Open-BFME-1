// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c-
// Open-BFME: resize wrapper for a vector-like array of 12-byte POD values,
// retail 0x007705D0, 93 bytes.

struct Rva007705D0Element
{
	int value[3];
};

struct Rva007705D0RandomAccessTag {};

// Retail calls the five-byte ILT entry for 0x75e820 with this signature.
void j_0000db89();
typedef Rva007705D0Element * (__cdecl *Rva007705D0CopyCall)(
	Rva007705D0Element *first,
	Rva007705D0Element *last,
	Rva007705D0Element *result,
	const Rva007705D0RandomAccessTag &tag,
	int *distance);

class Rva007705D0Vector
{
public:
	void resizeValue(unsigned int newSize, Rva007705D0Element value);
	void fillInsert(Rva007705D0Element *position, unsigned int count,
		const Rva007705D0Element &value);

private:
	Rva007705D0Element *m_begin;
	Rva007705D0Element *m_end;
	Rva007705D0Element *m_capacity;
};

void Rva007705D0Vector::resizeValue(
	unsigned int newSize, Rva007705D0Element value)
{
	unsigned int oldSize = (unsigned int)(m_end - m_begin);
	if (newSize < oldSize)
	{
		Rva007705D0Element *newEnd = m_begin + newSize;
		Rva007705D0RandomAccessTag tag;
		m_end = reinterpret_cast<Rva007705D0CopyCall>(j_0000db89)(
			m_end, m_end, newEnd, tag, 0);
	}
	else
	{
		fillInsert(m_end, newSize - oldSize, value);
		// Nothing defines this name; its pin is the five-byte ILT ?j_0001ceef@@YAXXZ. The
		// stub jumps to a matched body under another name, so bind that body.
		#pragma comment(linker, "/alternatename:?fillInsert@Rva007705D0Vector@@QAEXPAURva007705D0Element@@IABU2@@Z=?_M_fill_insert@?$vector@URva0076D560Record@@V?$allocator@URva0076D560Record@@@_STL@@@_STL@@QAEXPAURva0076D560Record@@IABU3@@Z")
	}
}
