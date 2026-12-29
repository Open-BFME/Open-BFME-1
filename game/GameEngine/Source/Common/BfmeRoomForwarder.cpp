// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline

// A reference parameter forwarded to a sibling member taking the object BY
// VALUE: the copy is built in the argument area by the StringBase<char>
// copy ctor alias at 0x00887B60. IDENTITY NOT RECOVERED; BfmeRoomZC is named
// to match the already-pinned callee ?bfmeRunZC@BfmeOwnZC@@QAEXVBfmeRoomZC@@PAX@Z.

#include "StringInline.h"

class BfmeRoomZC
{
public:
	BfmeRoomZC( const BfmeRoomZC &other ) : m_name( other.m_name ) {}
	~BfmeRoomZC() {}

private:
	AsciiString m_name;
};

class BfmeOwnZC
{
public:
	void bfmeCallZC( const BfmeRoomZC &name, void *extra );
	void bfmeRunZC( BfmeRoomZC name, void *extra );
};
// The defined body has another name; only its address is taken here.
extern "C" void __identifier("?lookupNamedItemB@BFMEScriptEngineFlagLookup@@QAEPAVBfmeNamedItem0033c340@@VAsciiString@@PAV3@@Z")() throw(...);
typedef void (BfmeOwnZC::*BfmeRunZCBodyFn)(BfmeRoomZC, void *);
static __forceinline BfmeRunZCBodyFn bfmeRunZCBody()
{
	union { void (*symbol)(); BfmeRunZCBodyFn member; } body;
	body.symbol = &__identifier("?lookupNamedItemB@BFMEScriptEngineFlagLookup@@QAEPAVBfmeNamedItem0033c340@@VAsciiString@@PAV3@@Z");
	return body.member;
}

void BfmeOwnZC::bfmeCallZC( const BfmeRoomZC &name, void *extra )
{
	(this->*bfmeRunZCBody())( name, extra );
}
