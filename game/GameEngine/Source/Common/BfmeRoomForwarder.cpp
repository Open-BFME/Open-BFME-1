// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline

#include "StringInline.h"

class BfmeRoomZC
{
public:
	AsciiString m_name;
};

class BfmeOwnZC
{
public:
	void bfmeCallZC( const BfmeRoomZC &name, void *extra );
};

class BfmeNamedItem0033c340;
class BFMEScriptEngineFlagLookup
{
public:
	BfmeNamedItem0033c340 *lookupNamedItemB(AsciiString name, AsciiString *outCanonical);
};

void BfmeOwnZC::bfmeCallZC( const BfmeRoomZC &name, void *extra )
{
	reinterpret_cast<BFMEScriptEngineFlagLookup *>(this)->lookupNamedItemB(
		name.m_name, static_cast<AsciiString *>(extra));
}
