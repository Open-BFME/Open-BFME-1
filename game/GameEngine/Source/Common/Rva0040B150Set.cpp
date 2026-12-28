// cl: /O2 /Ob0

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h
class UnicodeString
{
public:
	void set(const UnicodeString &);
};

extern "C" UnicodeString __identifier("?TheBfmeObject_00C6FF30@@3VGen_00C6FF30Target@@A");
#define g_rva0040b150_src __identifier("?TheBfmeObject_00C6FF30@@3VGen_00C6FF30Target@@A")
extern "C" UnicodeString __identifier("?TheBfmeObject_00C6FF20@@3VGen_00C6FF20Target@@A");
#define g_rva0040b150_dst __identifier("?TheBfmeObject_00C6FF20@@3VGen_00C6FF20Target@@A")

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
