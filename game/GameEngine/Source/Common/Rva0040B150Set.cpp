// cl: /O2 /Ob0

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h
class UnicodeString
{
public:
	void set(const UnicodeString &);
};

UnicodeString g_rva0040b150_src;
UnicodeString g_rva0040b150_dst;

// Slot 4 of vtable 0x010F0648.
class Rva0040B200Subsystem
{
public:
	virtual void reset();
};

void Rva0040B200Subsystem::reset()
{
	g_rva0040b150_dst.set(g_rva0040b150_src);
}
