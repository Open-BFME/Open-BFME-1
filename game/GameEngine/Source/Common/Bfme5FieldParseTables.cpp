// Open-BFME5 conversions: module-data field-parse table builders.

#include "../../Include/Common/FieldParse.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class MultiIniFieldParse
{
public:
	void add(const FieldParse *f, unsigned int n);
};

class DieMuxData
{
public:
	static const FieldParse *getFieldParse(void);
};

extern const FieldParse g_bfme5FieldsA[];
extern const FieldParse g_bfme5FieldsB[];
extern const FieldParse g_bfme5FieldsC[];
extern const FieldParse g_bfme5FieldsD[];

void __cdecl bfme5BuildFieldParseA(MultiIniFieldParse *p)
{
	p->add(g_bfme5FieldsA, 0x58);
	p->add(DieMuxData::getFieldParse(), 0x2c);
	p->add(g_bfme5FieldsB, 0);
}

void __cdecl bfme5BuildFieldParseB(MultiIniFieldParse *p)
{
	p->add(g_bfme5FieldsC, 0x14);
	p->add(DieMuxData::getFieldParse(), 0x7c);
	p->add(g_bfme5FieldsD, 0);
}

// The table this TU's matched body pushes, at retail VA 0x0108B0D0: 11 FieldParse
// entries read out of .rdata (keyword pointer, decorated parser, userData, field
// offset) and closed by the all-zero 16-byte terminator, 192 B in all.  These are the spawner fields
// bfme5BuildFieldParseA appends after the base block.

extern "C" void __identifier( "?parseInt@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_000324de@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?parseAsciiStringVectorAppend@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_0001096f@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_00018e7b@@YAXXZ" )( INI *, void *, void *, const void * );

const FieldParse g_bfme5FieldsB[] =
{
	{ "SpawnNumber", __identifier( "?parseInt@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x8 },
	{ "SpawnReplaceDelay", __identifier( "?j_000324de@@YAXXZ" ), 0, 0xC },
	{ "OneShot", __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x14 },
	{ "CanReclaimOrphans", __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x15 },
	{ "AggregateHealth", __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x16 },
	{ "ExitByBudding", __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x17 },
	{ "SpawnTemplateName", __identifier( "?parseAsciiStringVectorAppend@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x20 },
	{ "SpawnedRequireSpawner", __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x18 },
	{ "PropagateDamageTypesToSlavesWhenExisting", __identifier( "?j_0001096f@@YAXXZ" ), 0, 0x1C },
	{ "InitialBurst", __identifier( "?parseInt@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x10 },
	{ "RespectCommandLimit", __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x19 },
	{ 0, 0, 0, 0 }
};

// Retail .rdata VA 0x010CBE88 (64 B), the table bfme5BuildFieldParseB appends
// last: the sound to play, how long to wait before the kill, and whether it
// dies with its owner, closed by the zero terminator.
const FieldParse g_bfme5FieldsD[] =
{
	{ "SoundToPlay", __identifier( "?j_00018e7b@@YAXXZ" ), 0, 0x8 },
	{ "KillAfterMS", __identifier( "?j_000324de@@YAXXZ" ), 0, 0xC },
	{ "KillOnDeath", __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x10 },
	{ 0, 0, 0, 0 }
};

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?g_bfme5FieldsA@@3QBUFieldParse@@B=?g_bfmeBaseTableABF@@3QBUFieldParse@@B")
#pragma comment(linker, "/alternatename:?g_bfme5FieldsC@@3QBUFieldParse@@B=?g_bfmeBaseTableABF@@3QBUFieldParse@@B")
