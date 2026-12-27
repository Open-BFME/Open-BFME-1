// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

class __declspec(novtable) MemoryPoolObject
{
protected:
	virtual ~MemoryPoolObject() {}
};

#include "ascii_string.h"

class GameFont : public MemoryPoolObject
{
public:
	GameFont();

protected:
	virtual ~GameFont();

private:
	GameFont *m_next;
	AsciiString m_nameString;
};

GameFont::GameFont()
{
}

GameFont::~GameFont()
{
}
