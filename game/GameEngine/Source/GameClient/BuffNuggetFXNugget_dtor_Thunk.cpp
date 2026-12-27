// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5: BuffNuggetFXNugget destructor at 0x0042D7D0 (175B).
// Member offsets match the landed ctor thunk: six AsciiString templates
// at +0xC0..+0xD4, then the 12-byte tail at +0xE8, then the FXNugget base.
// The tail dtor is the ILT at 0x00026AB2 already pinned as
// ??1BuffNuggetFXNuggetMember@@QAE@XZ.

#include "../../Include/Common/ScalarTypes.h"



#include "ascii_string.h"
extern "C" void __identifier("??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../Libraries/Source/WWVegas/WWMath/color.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/FXList.h
class FXNugget
{
public:
	FXNugget();
	virtual ~FXNugget();

protected:
	int m_nuggetType;

private:
	unsigned char m_bfmeBaseData[0xAC];
};

class BuffNuggetFXNuggetMember
{
public:
	BuffNuggetFXNuggetMember();

	void *m_start;
	void *m_finish;
	void *m_end;
};

class __declspec(novtable) BuffNuggetFXNugget : public FXNugget
{
public:
	BuffNuggetFXNugget();
	virtual ~BuffNuggetFXNugget();

private:
	int m_buffType;
	Bool m_isComplexBuff;
	unsigned char m_padB9[3];
	UnsignedInt m_buffLifeTime;
	AsciiString m_buffThingTemplate;
	AsciiString m_buffOrcTemplate;
	AsciiString m_buffInfantryTemplate;
	AsciiString m_buffCavalryTemplate;
	AsciiString m_buffTrollTemplate;
	AsciiString m_buffMumakilTemplate;
	Real m_extrusion;
	RGBColor m_color;
	BuffNuggetFXNuggetMember m_member;
};

// ??1BuffNuggetFXNugget@@UAE@XZ
BuffNuggetFXNugget::~BuffNuggetFXNugget()
{
	typedef void (BuffNuggetFXNuggetMember::*Destructor)();
	union { void *asVoid; Destructor asMember; } destructorCast;
	destructorCast.asVoid = (void *)__identifier("??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ");
	(m_member.*destructorCast.asMember)();
}
