// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Gen_ctor_004b02a0's destructor is the polymorphic teardown at retail 0x004B0350.  The
// derived object owns an AsciiString at +0x08.  Its destructor first reports
// DeleteButtonFlash for that string, then releases the string and reseats the
// base vftable.
#include "../../../Libraries/Source/string/StringBase.h"

struct GenStringData
{
	int m_refCount;
	int m_capacity;
};

class GenString
{
public:
	GenStringData *m_data;
};

extern void DeleteButtonFlash(const GenString *value);

#include "ascii_string.h"

class Gen_dtor_004b05d0Base
{
public:
	virtual ~Gen_dtor_004b05d0Base() {}

private:
	int m_baseField;
};

class Gen_ctor_004b02a0 : public Gen_dtor_004b05d0Base
{
public:
	virtual ~Gen_ctor_004b02a0();

private:
	AsciiString m_flashName;
};

Gen_ctor_004b02a0::~Gen_ctor_004b02a0()
{
	DeleteButtonFlash((const GenString *)&m_flashName);
}
