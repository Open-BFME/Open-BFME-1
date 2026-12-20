// Retail tail-jumps to the complete STLport stream buffer destructor.
// Preserve the opaque wrapper's EAX pass-through instead of synthesizing
// a return of this after the call.
extern "C" void __identifier("??1?$basic_streambuf@DV?$char_traits@D@_STL@@@_STL@@UAE@XZ")();
extern "C" unsigned char __identifier("??_7stdio_streambuf_base@_SgI@@6B@")[];
extern "C" __declspec(dllimport) int __cdecl fflush(void *stream);

class BfmeThingDFH
{
public:
	BfmeThingDFH *bfmeGoDFH();
	void *m_bfmeVft;
	unsigned char m_bfmeGap[0x50];
	void *m_bfmeStream;
};

BfmeThingDFH *BfmeThingDFH::bfmeGoDFH()
{
	void *p = m_bfmeStream;
	m_bfmeVft = __identifier("??_7stdio_streambuf_base@_SgI@@6B@");
	fflush(p);
	typedef BfmeThingDFH *(BfmeThingDFH::*Tail)();
	union { void (*address)(); Tail member; } tail = {
		__identifier("??1?$basic_streambuf@DV?$char_traits@D@_STL@@@_STL@@UAE@XZ")
	};
	return (this->*tail.member)();
}
