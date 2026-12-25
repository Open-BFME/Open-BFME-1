// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: NamedTimerInfo's complete destructor at retail RVA 0x0043DB30
// (83 bytes) and scalar-deleting destructor at 0x0043DB00 (30 bytes).
// The exact constructor at 0x0043DAE0 installs vtable 0x010F5758. Its two
// members at +4 and +8 are the retail AsciiString and UnicodeString objects
// destroyed here in reverse order. Vtable slot zero routes through ILT
// 0x0003B42B to the deleting wrapper, which calls the complete destructor
// through ILT 0x000198A3. The protected destructor matches the pool-glue
// declaration used by the original NamedTimerInfo class.

class BfmeNamedTimerAsciiString
{
public:
	~BfmeNamedTimerAsciiString();

private:
	int m_data;
};

class BfmeNamedTimerUnicodeString
{
public:
	~BfmeNamedTimerUnicodeString();

private:
	int m_data;
};

class NamedTimerInfo
{
public:
	virtual ~NamedTimerInfo();

private:
	friend void forceNamedTimerInfoDeletingDestructor();
	BfmeNamedTimerAsciiString m_timerName;
	BfmeNamedTimerUnicodeString m_timerText;
};

NamedTimerInfo::~NamedTimerInfo()
{
}

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceNamedTimerInfoDeletingDestructor(const NamedTimerInfo &that)
{
	NamedTimerInfo value(that);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??1BfmeNamedTimerAsciiString@@QAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:??1BfmeNamedTimerUnicodeString@@QAE@XZ=?releaseBuffer@?$StringBase@G@@AAEXXZ")
