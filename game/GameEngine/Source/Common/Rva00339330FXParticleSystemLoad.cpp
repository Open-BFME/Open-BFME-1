// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// The vtable at 0x010E75C0 belongs to the twelve-byte FX particle-system
// service created by the retail factory.  Its slot 8 body loads the FX
// particle-system definitions through the three-string INI entry point.

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class Xfer;
enum INILoadType { INI_LOAD_INVALID, INI_LOAD_OVERWRITE };

class INI
{
public:
	INI();
	~INI();
	bool loadBlock(AsciiString filename, AsciiString blockType,
		AsciiString blockName, INILoadType loadType, Xfer *pXfer);

private:
	char m_unported[0x848];
};

class Rva010E75C0FXParticleSystemManager
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void reset();
	virtual void Rva00339330LoadFXParticleSystem(const char *name);
};

void Rva010E75C0FXParticleSystemManager::Rva00339330LoadFXParticleSystem(
	const char *name)
{
	reset();
	INI ini;
	ini.loadBlock(AsciiString("Data\\INI\\FXParticleSystem.ini"),
		AsciiString("FXParticleSystem"),
		AsciiString(name), INI_LOAD_OVERWRITE, 0);
}
