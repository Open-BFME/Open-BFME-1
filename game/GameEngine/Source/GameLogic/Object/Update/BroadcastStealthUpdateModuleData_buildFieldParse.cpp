// cl: /DNDEBUG /MD /EHsc

// BroadcastStealthUpdateModuleData::buildFieldParse, retail 0x00289800. The
// name was on its five-byte incremental-link thunk at 0x000094F3, whose source
// forwarded through a shim rather than describing anything. A thunk is not the
// method.
//
// Two calls to MultiIniFieldParse::add, a name the ledger already has. The
// second argument is the offset the table's stores are relative to: 0x2C for
// the inherited table and 0 for this class's own, which is what says the first
// belongs to a base whose data starts there.

#include "../../../../Include/Common/ScalarTypes.h"

class INI;
#include "../../../../Include/Common/FieldParse.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class MultiIniFieldParse
{
public:
	void add( const FieldParse *table, UnsignedInt offset );
};

// The inherited (upgrade mux) table at VA 0x010898A0; data_rows.csv owns it.
extern const FieldParse g_bfmeBaseTableABF[];
extern "C" void __identifier("?Rva0002032EBitFlagsParseThunk@@YAXXZ")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// This class's own table, 3 FieldParse entries and the all-zero terminator at
// retail VA 0x010BCAA0 (64 B); AllowKindOf's proc is the BitFlags parser thunk
// the ledger already names.
extern const FieldParse TheBroadcastStealthOwnFieldParse[] =
{
	{ "AllowKindOf",	__identifier("?Rva0002032EBitFlagsParseThunk@@YAXXZ"),	0, 0x8 },
	{ "Radius",	__identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x20 },
	{ "DelayBetweenUpdates",	__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x24 },
	{ 0, 0, 0, 0 }
};

class BroadcastStealthUpdateModuleData
{
public:
	static void buildFieldParse( MultiIniFieldParse &p );
};

// ?buildFieldParse@BroadcastStealthUpdateModuleData@@SAXAAVMultiIniFieldParse@@@Z
/*static*/ void BroadcastStealthUpdateModuleData::buildFieldParse( MultiIniFieldParse &p )
{
	p.add( g_bfmeBaseTableABF, 0x2C );
	p.add( TheBroadcastStealthOwnFieldParse, 0 );
}
