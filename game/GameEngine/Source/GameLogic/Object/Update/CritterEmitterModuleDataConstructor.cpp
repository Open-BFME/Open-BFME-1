// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// The registration proves the CritterEmitter role; the derived class and factory spellings remain unknown.
#include <vector>

class INI;
class MultiIniFieldParse;
class FXList;
class ObjectCreationList;

class Xfer;

#include "../../../../Include/Common/bfme_module_data_slots.h"

class Snapshot
{
public:
	virtual ~Snapshot() {}
	virtual void crc(Xfer *) = 0;
	virtual void xfer(Xfer *) = 0;
	virtual void loadPostProcess() = 0;
};

class ModuleData : public Snapshot
{
private:
	unsigned int m_moduleTag;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_OWN_SLOTS( ModuleData )
};

class Rva0028BB10ModuleData : public ModuleData
{
public:
	Rva0028BB10ModuleData();
	virtual ~Rva0028BB10ModuleData();
	static ModuleData *create(INI *ini);
	static void buildFieldParse(MultiIniFieldParse &parse);
private:
	std::vector<const FXList *> m_fx;
	std::vector<const ObjectCreationList *> m_spawnObjects;
	unsigned int m_field20;
};

Rva0028BB10ModuleData::Rva0028BB10ModuleData()
	: m_field20(0)
{
}
