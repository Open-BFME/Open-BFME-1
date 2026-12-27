// cl: /DNDEBUG /MD /EHsc

// The subsystem whose table is 0x010F0648. The destructor destroys the narrow
// string at +0x08 and chains to SubsystemInterface; Rva006E1700's constructor
// runs the constructor as its base. The class name is not proven and stays
// address-derived; the slots are named by position.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual bool loadIniFilesFromLegend();
	virtual void postProcessLoad();
	virtual void reset() = 0;
	virtual void update() = 0;
	virtual bool rva00067940(int arg);
	virtual void unidentifiedSlot07();
	virtual void unidentifiedSlot08(int arg);

private:
	void *m_name;
};

class Rva0040B200Subsystem : public SubsystemInterface
{
public:
	Rva0040B200Subsystem();
	virtual ~Rva0040B200Subsystem();
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual void run();

private:
	AsciiString m_string;
};

Rva0040B200Subsystem::Rva0040B200Subsystem()
{
}

void Rva0040B200Subsystem::init() {}
void Rva0040B200Subsystem::update() {}

// ??1Rva0040B200Subsystem@@UAE@XZ
Rva0040B200Subsystem::~Rva0040B200Subsystem()
{
}
