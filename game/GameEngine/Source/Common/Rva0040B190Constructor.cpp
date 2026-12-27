// cl: /DNDEBUG /MD /O2 /EHsc

// Constructor 0x0040B190 of the subsystem whose table 0x010F0648 the destructor
// 0x0040B200 stores. Rva006E1700's constructor runs it as its base. Slots 1, 4
// and 5 keep their address names, so this view is not polymorphic and stores
// the table by its recorded name.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md

class SubsystemInterface
{
public:
	SubsystemInterface();

protected:
	void *volatile m_vtable;

private:
	void *m_name;
};

extern "C" void *__identifier("??_7Rva0040B200Subsystem@@6B@")[];

class Rva0040B200Subsystem : public SubsystemInterface
{
public:
	Rva0040B200Subsystem();

private:
	void *m_string;
};

Rva0040B200Subsystem::Rva0040B200Subsystem()
{
	m_vtable = __identifier("??_7Rva0040B200Subsystem@@6B@");
	m_string = 0;
}
