// cl: /EHsc /Igame/Libraries/Source/WWVegas/WWLib

// W3DStreakDrawModuleData's matched constructor places its AsciiString texture
// name at +0x20.  Destruction restores the module-data base vptr after tearing
// down that string, exactly as the retail EH-protected body does.

#include "ascii_string.h"

extern "C" const void *__identifier("??_7W3DStreakDrawModuleDataBase@@6B@")[];

class __declspec(novtable) W3DStreakDrawModuleDataBaseView
{
public:
	virtual ~W3DStreakDrawModuleDataBaseView() { *(const void ***)this = __identifier("??_7W3DStreakDrawModuleDataBase@@6B@"); }

private:
	unsigned int m_word;
};

class W3DStreakDrawModuleData : public W3DStreakDrawModuleDataBaseView
{
public:
	virtual ~W3DStreakDrawModuleData();

private:
	unsigned char m_fields08[ 0x18 ];
	AsciiString m_textureName;
};

W3DStreakDrawModuleData::~W3DStreakDrawModuleData()
{
}
