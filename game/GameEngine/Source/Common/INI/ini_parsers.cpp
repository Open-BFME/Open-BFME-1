// cl: /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Ob1 /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/ini_inline /Iinputs/reference/shims/ini /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport
// readable body of ??0DamDieModuleData@@: game/GameEngine/Source/GameLogic/Object/Die/DamDie.cpp
// readable body of ??0EjectPilotDieModuleData@@: game/GameEngine/Source/GameLogic/Object/Die/EjectPilotDie.cpp
// readable body of ??0HiveStructureBodyModuleData@@: game/GameEngine/Source/GameLogic/Object/Body/HiveStructureBody.cpp
// readable body of ??0JetAIUpdateModuleData@@: game/GameEngine/Source/GameLogic/Object/Update/AIUpdate/JetAIUpdate.cpp
// readable body of ??0MinefieldBehaviorModuleData@@: game/GameEngine/Source/GameLogic/Object/Behavior/MinefieldBehavior.cpp
// readable body of ??0RailedTransportDockUpdateModuleData@@QAE@XZ: game/GameEngine/Source/GameLogic/Object/Update/DockUpdate/RailedTransportDockUpdate.cpp
// readable body of ??0RebuildHoleExposeDieModuleData@@: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source/GameLogic/Object/Die/RebuildHoleExposeDie.cpp
// readable body of ??0W3DModelDrawModuleData@@QAE@XZ: game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DModelDraw.cpp
// readable body of ??0W3DOverlordAircraftDrawModuleData@@: game/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DOverlordAircraftDraw.cpp
// readable body of ?getNextSubToken@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?initFromINI@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?initFromINIMultiProc@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseAngleReal@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseAsciiStringVectorAppend@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseBitInInt32@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseBool@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseByteSizedIndexList@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseColorInt@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseIndexList@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseInt@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseLookupList@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parsePercentToReal@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parsePositiveNonZeroReal@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseRGBAColorInt@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseRGBColor@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseReal@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseShort@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseUnsignedByte@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseUnsignedInt@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseUnsignedShort@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
//
// The other half of retail's INI reader. BFME compiles INI's field parsers in
// two translation units and the split is visible in the binary: these eleven sit
// at 0x00851050..0x00852E60 and INLINE INI::getNextToken (each carries its own
// "Expected additional data after '%s'" throw), while the template/store parsers
// -- parseScience, parseThingTemplate, parseFXList and friends -- sit in a
// different arena at 0x000B8E80..0x000BB040 and CALL it out of line. A single TU
// cannot produce both, so ini.cpp keeps that group and this file takes this one.
//
// The include path puts inputs/reference/shims/ini_inline first: its Common/INI.h is
// the same header with getNextToken inline and BFME's member layout (m_seps at
// +0x414, with no 8K m_readBuffer ahead of m_buffer).
#include "PreRTS.h"
#include "Common/INI.h"
















//-------------------------------------------------------------------------------------------------
// INI::parseBitString32: the retail body lives in INI_parseBitString32_Thunk.cpp.







//-------------------------------------------------------------------------------------------------
// INI::parseBitString8: the retail body lives in INI_parseBitString32_Thunk.cpp.



//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void INI::parseAsciiStringVector( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	// Empty the vector, then reuse the append parser rather than re-reading the
	// tokens here: retail calls vector<AsciiString>::erase(begin, end) and then
	// tail-calls parseAsciiStringVectorAppend with the same four arguments.
	std::vector<AsciiString>* asv = (std::vector<AsciiString>*)store;
	asv->erase(asv->begin(), asv->end());
	INI::parseAsciiStringVectorAppend(ini, NULL, store, NULL);
}

//-------------------------------------------------------------------------------------------------
// MultiIniFieldParse::add is inline in this TU's Common/INI.h; force the
// out-of-line COMDAT retail keeps at 0x00850920.
#pragma auto_inline(off)
void bfme_force_multi_ini_field_parse_add_emission(MultiIniFieldParse &p, const FieldParse *f, UnsignedInt e)
{
	p.add(f, e);
}
#pragma auto_inline(on)

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// Retail INI::INI (0x00851230) is provided by INIDefaultConstructorThunk.cpp.

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// Retail INI::~INI (0x008512E0) is provided by INIDestructorThunk.cpp.


//-------------------------------------------------------------------------------------------------
// Every integer INI field lands here. BFME first runs the token through the
// macro table (see INI::preprocessMacro) and reports the SUBSTITUTED text in the
// error, not the original token.
#pragma auto_inline(off)
Int bfme_force_ini_scan_int_emission(const char *token) { return INI::scanInt(token); }
#pragma auto_inline(on)




//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// Retail's element here is AsciiString, but the vector<AsciiString> COMDAT this
// TU reaches is the copy at 0x00063700 -- the one whose element copy calls
// StringBase<char>'s constructor out of line, which 38 retail sites encode. The
// ledger names that instantiation after its address, so spell the element with
// that name or the REL32 resolver walks to the other copy at 0x00757C70.
class Open2Elem063700
{
public:
	Open2Elem063700( const Open2Elem063700 &source )
	{
		((AsciiString *)this)->AsciiString::AsciiString( *(const AsciiString *)&source );
	}

	~Open2Elem063700()
	{
		((AsciiString *)this)->AsciiString::~AsciiString();
	}

private:
	void *m_text;
};

void INI::parseAsciiStringVectorAppend( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	std::vector<Open2Elem063700>* asv = (std::vector<Open2Elem063700>*)store;
	// nope, don't clear. duh.
	// asv->clear();
	for (const char *token = ini->getNextTokenOrNull(); token != NULL; token = ini->getNextTokenOrNull())
	{
		AsciiString value(token);
		asv->push_back(*(const Open2Elem063700 *)&value);
	}
}

//-------------------------------------------------------------------------------------------------
// ?initFromINIMulti@INI@@QAEXPAXABVMultiIniFieldParse@@@Z: retail body 0x00851910 lives in game/GameEngine/Source/Common/INI/INI_initFromINIMulti.cpp; the Zero Hour body here was a second strong definition.
// The removed body was the only emitter of these inline rows; keep them emitted.
// ?forceIniParsersGetNthFieldParse@@YAPAXXZ absent-from-retail
void *forceIniParsersGetNthFieldParse() { const FieldParse *(MultiIniFieldParse::*f)(Int) const = &MultiIniFieldParse::getNthFieldParse; return *(void **)&f; }
// ?forceIniParsersGetNthExtraOffset@@YAPAXXZ absent-from-retail
void *forceIniParsersGetNthExtraOffset() { UnsignedInt (MultiIniFieldParse::*f)(Int) const = &MultiIniFieldParse::getNthExtraOffset; return *(void **)&f; }
// ?forceIniParsersGetSeps@@YAPAXXZ absent-from-retail
void *forceIniParsersGetSeps() { const char *(INI::*f)(void) const = &INI::getSeps; return *(void **)&f; }

// These rows are inline members the parsers used here before they moved to
// Libraries/Source/ini/INI.cpp; each needs one out-of-line use to be emitted.
// ?forceIniParsersGetSepsColon@@YAPAXXZ absent-from-retail
void *forceIniParsersGetSepsColon() { const char *(INI::*f)(void) const = &INI::getSepsColon; return *(void **)&f; }
// ?forceIniParsersGetSepsPercent@@YAPAXXZ absent-from-retail
void *forceIniParsersGetSepsPercent() { const char *(INI::*f)(void) const = &INI::getSepsPercent; return *(void **)&f; }
// ?forceIniParsersGameMakeColor@@YAPAXXZ absent-from-retail
void *forceIniParsersGameMakeColor() { return (void *)&GameMakeColor; }
#pragma inline_depth(0)
// ?forceIniParsersMultiCtor@@YAHXZ absent-from-retail
Int forceIniParsersMultiCtor() { MultiIniFieldParse p; return p.getCount(); }
#pragma inline_depth()
