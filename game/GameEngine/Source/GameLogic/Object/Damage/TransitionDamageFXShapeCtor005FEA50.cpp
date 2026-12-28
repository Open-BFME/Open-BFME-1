// cl: /DNDEBUG /MD /GX- /O2 /Ob2

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?LoadPostProcess@WindModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005ECB60@@WBM@AEXXZ")() throw(...);

class Thing;
class ModuleData;

class TransitionDamageFXShapePrimary005FEA50
{
public:
	TransitionDamageFXShapePrimary005FEA50( Thing *, const ModuleData * );
	virtual void primarySlot();

private:
	unsigned int m_storage[ 4 ];
};

class TransitionDamageFXShapeInterfaceA005FEA50
{
public:
	virtual void interfaceASlot() = 0;
};

class TransitionDamageFXShapeInterfaceB005FEA50
{
public:
	virtual void interfaceBSlot() = 0;
};

class TransitionDamageFXShapeMemberBase005FEA50
{
public:
	BFME_TABLE_BASE
	TransitionDamageFXShapeMemberBase005FEA50();
	BFME_TABLE_SLOT( memberBaseSlot, TransitionDamageFXShapeMemberBase005FEA50, "?handle@Rva005ECB60@@WBM@AEXXZ" )
};

class TransitionDamageFXShapeMember005FEA50
	: public TransitionDamageFXShapeMemberBase005FEA50
{
public:
	BFME_TABLE_BASE
	TransitionDamageFXShapeMember005FEA50()
		: TransitionDamageFXShapeMemberBase005FEA50() {}
	BFME_TABLE_SLOT( memberSlot, TransitionDamageFXShapeMember005FEA50, "?LoadPostProcess@WindModuleInfo@FXParticleSystem@@UAEXXZ" )
};

class TransitionDamageFXShapeBase005FEA50
	: public TransitionDamageFXShapePrimary005FEA50,
	  public TransitionDamageFXShapeInterfaceA005FEA50,
	  public TransitionDamageFXShapeInterfaceB005FEA50
{
public:
	TransitionDamageFXShapeBase005FEA50( Thing *thing, const ModuleData *moduleData )
		: TransitionDamageFXShapePrimary005FEA50( thing, moduleData ) {}
	virtual void baseShapeSlot() = 0;

private:
	TransitionDamageFXShapeMember005FEA50 m_member;
};

class TransitionDamageFXShape005FEA50
	: public TransitionDamageFXShapeBase005FEA50
{
public:
	TransitionDamageFXShape005FEA50( Thing *, const ModuleData * );
	virtual void shapeSlot() = 0;
};

TransitionDamageFXShape005FEA50::TransitionDamageFXShape005FEA50(
	Thing *thing, const ModuleData *moduleData )
	: TransitionDamageFXShapeBase005FEA50( thing, moduleData ) {}
