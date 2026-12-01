#include "../../../../../Include/Common/FieldParse.h"

class MultiIniFieldParse
{
public:
	void add(const FieldParse *fields, unsigned int extraOffset);
};

class DockUpdateModuleData
{
public:
	static void buildFieldParse(MultiIniFieldParse &parse);
};

class INI
{
public:
	static void parseDurationReal(INI *ini, void *instance, void *store, const void *userData);
};

// Retail .rdata VA 0x010CAE38: one entry plus the terminator (32 B), parsed by
// ?parseDurationReal@INI (its ILT 0x0003D9B0, an E9 stub to the body at
// 0x000B9C30).
extern const FieldParse RepairDockUpdateModuleDataFieldParse[] =
{
	{ "TimeForFullHeal", INI::parseDurationReal, 0, 0x10 },
	{ 0, 0, 0, 0 }
};

class RepairDockUpdateModuleData : public DockUpdateModuleData
{
public:
	static void buildFieldParse(MultiIniFieldParse &parse);
};

void RepairDockUpdateModuleData::buildFieldParse(MultiIniFieldParse &parse)
{
	DockUpdateModuleData::buildFieldParse(parse);
	parse.add(RepairDockUpdateModuleDataFieldParse, 0);
}
