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
	static void parseDurationUnsignedInt(INI *ini, void *instance, void *store, const void *userData);
};

// Retail .rdata VA 0x010CABE0: two entries plus the terminator (48 B). Both
// parse through ?parseDurationUnsignedInt@INI (its ILT 0x000324DE, an E9 stub
// whose target is the body at 0x000B9C60), which is how the sibling
// MonsterDockUpdate table spells the same function.
extern const FieldParse RailedTransportDockUpdateModuleDataFieldParse[] =
{
	{ "PullInsideDuration", INI::parseDurationUnsignedInt, 0, 0x10 },
	{ "PushOutsideDuration", INI::parseDurationUnsignedInt, 0, 0x14 },
	{ 0, 0, 0, 0 }
};

class RailedTransportDockUpdateModuleData : public DockUpdateModuleData
{
public:
	static void buildFieldParse(MultiIniFieldParse &parse);
};

void RailedTransportDockUpdateModuleData::buildFieldParse(MultiIniFieldParse &parse)
{
	DockUpdateModuleData::buildFieldParse(parse);
	parse.add(RailedTransportDockUpdateModuleDataFieldParse, 0);
}
