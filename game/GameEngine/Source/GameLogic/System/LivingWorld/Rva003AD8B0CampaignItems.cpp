// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#include <vector>
#include "ascii_string.h"

class UnicodeString;

struct Rva003C1C50Coord
{
	int x;
	int y;
};

extern "C" void __identifier("?rva28@Rva003AD380@@QBE?AVAsciiString@@XZ")() throw(...);
// A 0x30-byte item record. Its by-value getters are the retail copies at the
// addresses in their names.
class Rec003AD8B0
{
public:
	__forceinline AsciiString rva003AD380() const
	{
		union { void (*symbol)(); AsciiString (Rec003AD8B0::*member)() const; } call;
		call.symbol = &__identifier("?rva28@Rva003AD380@@QBE?AVAsciiString@@XZ");
		return (this->*call.member)();
	}
	AsciiString rva003AD350(void) const;
	AsciiString rva003AD320(void) const;
	AsciiString rva003AD290(void) const;
	AsciiString rva003AD260(void) const;
	Rva003C1C50Coord rva003AC9F0(void) const;
	AsciiString rva003AD2C0(void) const;
	AsciiString rva003AD2F0(void) const;

	// Retail copies each byte through a stack slot: these are getters there.
	char isFlag(void) const { return m_flag; }
	char isEnabled(void) const { return m_enabled; }
	char isFinal(void) const { return m_final; }
	char m_pad00[0x18];
	char m_flag;
	char m_enabled;
	char m_pad1A[0x12];
	char m_final;
	char m_pad2D[0x03];
};

class Glo012F1028Type
{
public:
	bool addItem(const UnicodeString &name, const UnicodeString &secondName,
		const Rva003C1C50Coord &coord, char flag, char enabled,
		const UnicodeString &label, const AsciiString &ascii,
		const UnicodeString &description, char finalFlag);
};

class BfmeLivingWorldCampaignManager
{
public:
	void rva003B4250(const AsciiString &key, const AsciiString &b, const AsciiString &c);
};

extern "C" Glo012F1028Type *__identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A");
#define Glo012F1028 __identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A")
extern "C" BfmeLivingWorldCampaignManager *__identifier("?TheLivingWorldCampaignManager@@3PAVLivingWorldCampaignManager@@A");
#define TheLivingWorldCampaignManager __identifier("?TheLivingWorldCampaignManager@@3PAVLivingWorldCampaignManager@@A")

class Glo012F1024Item
{
public:
	void j_0001eb9b(void);

private:
	char m_head[0x20];
	_STL::vector<Rec003AD8B0> m_recs;
};

// The strings are passed through as one-pointer objects; addItem's recorded
// signature spells four of them as UnicodeString.
#define U(x) (const UnicodeString &)(const AsciiString &)(x)

// Retail 0x003AD8B0, 524 bytes: for every record at +0x20, add an item to the
// object at VA 0x012F1028, then hand its three strings to the living world
// campaign manager.
void Glo012F1024Item::j_0001eb9b(void)
{
	for (unsigned int index = 0; index < m_recs.size(); ++index)
	{
		const Rec003AD8B0 &record = m_recs[index];
		Glo012F1028->addItem(U(record.rva003AD260()), U(record.rva003AD290()), record.rva003AC9F0(),
			record.isFlag(), record.isEnabled(), U(record.rva003AD320()), record.rva003AD350(),
			U(record.rva003AD380()), record.isFinal());
		TheLivingWorldCampaignManager->rva003B4250(record.rva003AD2F0(), record.rva003AD260(),
			record.rva003AD2C0());
	}
}
