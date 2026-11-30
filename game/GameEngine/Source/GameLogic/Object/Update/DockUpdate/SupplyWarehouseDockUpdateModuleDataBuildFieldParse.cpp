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

extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

// The module's own table, 32 B of entries plus the terminator at retail VA
// 0x010CB294; MultiIniFieldParse::add applies the inherited 0x2C base offset.
extern const FieldParse SupplyWarehouseDockUpdateModuleDataFieldParse[] =
{
	{ "StartingBoxes",	__identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x10 },
	{ "DeleteWhenEmpty",	__identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"),	0, 0x14 },
	{ 0, 0, 0, 0 }
};

class SupplyWarehouseDockUpdateModuleData : public DockUpdateModuleData
{
public:
	static void buildFieldParse(MultiIniFieldParse &parse);
};

void SupplyWarehouseDockUpdateModuleData::buildFieldParse(MultiIniFieldParse &parse)
{
	DockUpdateModuleData::buildFieldParse(parse);
	parse.add(SupplyWarehouseDockUpdateModuleDataFieldParse, 0);
}
