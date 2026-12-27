// cl: /O2 /Ob0

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h
class UnicodeString
{
public:
	void set(const UnicodeString &);
};

UnicodeString g_rva0040b130;

// Slot 9 of vtable 0x010F0648.
class Rva0040B200Subsystem
{
public:
	virtual void run();

private:
	void *m_name;
	UnicodeString m_str;
};

void Rva0040B200Subsystem::run()
{
	m_str.set(g_rva0040b130);
}
