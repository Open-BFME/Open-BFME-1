// ??0Gen0000D33C@@QAE@PAVGameFont@@MMHHHH@Z
// Constructor of the address-derived font-row display class whose destructor
// ??1Gen0000D33C@@QAE@XZ (0x00435780) is matched in GenDtor006952C0.cpp.
// Retail 0x004354F0 (517 B), reached through ILT 0x00026AFD from
// MilesAudioManager 0x00695B80 and W3DDisplay 0x006EE3F0; the same address is
// also pinned as ??0Rva00435A40Sink (MilesAudioManagerRva006AF840.cpp view).
// Shape: the float fields are assigned in member order; m_68 reads back m_60
// (handoff attempt_support/20261107-004354f0-member-order-floats.md).
// cl: /DNDEBUG /DWIN32 /MD /EHsc /O2 /Ob2 /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

#define _STLP_NO_EXCEPTIONS 1
#include <vector>

#include "../../Include/Common/ScalarTypes.h"
#include "../../Include/Common/ScalarTypes/WideChar.h"


class GameFont;
class UnicodeString;
class DisplayString;

struct Gen_t_004353c0_p8cd
{
	Int m_data[2];
	Gen_t_004353c0_p8cd();
	Gen_t_004353c0_p8cd(const Gen_t_004353c0_p8cd &other);
	~Gen_t_004353c0_p8cd();
	Gen_t_004353c0_p8cd &operator=(const Gen_t_004353c0_p8cd &other);
};

class BfmeItemKA
{
public:
	void bfmeDoKA();
};

class Rva0048EC80Manager
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0c() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1c() = 0;
	virtual void slot20() = 0;
	virtual DisplayString *newDisplayString() = 0;
};

class DisplayString
{
public:
	virtual void slot00() = 0;
	virtual void setText(UnicodeString text) = 0;
	virtual void slot08() = 0;
	virtual void slot0c() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void setFont(GameFont *font) = 0;
	virtual void slot1c() = 0;
	virtual void slot20() = 0;
	virtual void slot24() = 0;
	virtual void slot28() = 0;
	virtual void slot2c() = 0;
	virtual void slot30() = 0;
	virtual void slot34() = 0;
	virtual void slot38() = 0;
	virtual void getSize(Int *height, Int *width) = 0;
};

// Retail 0x012F12CC: use the existing data owner; retain the local pointee view.
extern class DisplayStringManager *TheDisplayStringManager;
// The vector at 0x012F146C is defined by Rva00C6B6C0StaticInit.cpp under this name.
class Gen_00C6FFC0Target;
extern Gen_00C6FFC0Target TheBfmeObject_00C6FFC0;

// The constructor passes the sample string by value through DisplayString.
#include "../../../Libraries/Source/string/StringBase.h"

class UnicodeString : private StringBase<WideChar>
{
public:
	UnicodeString(const WideChar *text) : StringBase<WideChar>(text) {}
	UnicodeString(const UnicodeString &other) : StringBase<WideChar>(other) {}
	~UnicodeString() {}
};

class Gen0000D33C : public BfmeItemKA
{
public:
	Gen0000D33C(GameFont *font, float width, float height,
		Int scaledWidth, Int value60, Int value58, Int value64);
	~Gen0000D33C();
	void publish(const UnicodeString &text, unsigned int color);

private:
	DisplayString *m_00;
	GameFont *m_04;
	_STL::vector<Gen_t_004353c0_p8cd> m_08;
	Int m_14;
	Int m_18;
	Int m_1c;
	Int m_20;
	Int m_24;
	Int m_28;
	Int m_2c;
	Int m_30;
	DisplayString **m_34;
	Int *m_38;
	Int m_3c;
	Int m_40;
	Int m_44;
	float m_48;
	float m_4c;
	float m_50;
	float m_54;
	float m_58;
	float m_5c;
	float m_60;
	float m_64;
	float m_68;
};

Gen0000D33C::Gen0000D33C(GameFont *font, float width, float height,
	Int scaledWidth, Int value60, Int value58, Int value64) :
	m_00(0),
	m_04(font),
	m_08(),
	m_14(4),
	m_18(value58),
	m_1c(0),
	m_20(scaledWidth),
	m_24(value60),
	m_28(0),
	m_2c(value64),
	m_30(0),
	m_34(0),
	m_38(0),
	m_3c(0),
	m_40(0),
	m_44(0),
	m_48(0.0f),
	m_4c(0.0f),
	m_50(0.0f),
	m_54(0.0f),
	m_58(0.0f),
	m_5c(0.0f),
	m_60(0.0f),
	m_64(0.0f),
	m_68(0.0f)
{
	m_34 = new DisplayString *[m_24];
	m_38 = new Int[m_24];

	for (Int i = 0; i < m_24; ++i)
	{
		m_34[i] = reinterpret_cast<Rva0048EC80Manager *>(TheDisplayStringManager)->newDisplayString();
		m_34[i]->setFont(m_04);
	}

	m_34[0]->setText(UnicodeString(L" "));
	Int textWidth;
	Int textHeight;
	m_34[0]->getSize(&textHeight, &textWidth);

	m_30 = textWidth;
	m_48 = (float)textWidth * 0.06666667f;
	m_4c = width;
	Int rowWidth = (m_24 - 1) * textWidth;
	float rowBottom = height - (float)rowWidth;
	m_50 = rowBottom;
	m_54 = (float)m_20 + width;
	m_58 = height;
	Int halfTextWidth = textWidth >> 1;
	float widthWithHalf = width + (float)halfTextWidth;
	m_5c = widthWithHalf;
	m_60 = rowBottom + (float)halfTextWidth;
	Int earlierRowWidth = (m_24 - 2) * textWidth;
	m_64 = (float)m_20 - (float)textWidth + widthWithHalf;
	m_68 = (float)earlierRowWidth + m_60;

	((_STL::vector<BfmeItemKA *> *)&TheBfmeObject_00C6FFC0)->push_back(this);

	m_00 = reinterpret_cast<Rva0048EC80Manager *>(TheDisplayStringManager)->newDisplayString();
	m_00->setFont(font);
}

// Retail reaches these callees at the addresses below, where the matched bodies
// carry the names on the right.
// 0x008881D0
#pragma comment(linker, "/alternatename:??1Gen_t_004353c0_p8cd@@QAE@XZ=?releaseBuffer@?$StringBase@G@@AAEXXZ")
