// cl: /DNDEBUG /MD /GX- /O2 /Ob2

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?LoadPostProcess@WindModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005ECB60@@WBM@AEXXZ")() throw(...);

// Matched base constructors at 0x005DD290 and 0x005FE6C0.
extern "C" void __identifier( "??0BfmeHolderCU@@QAE@PAPAVBfmeListCU@@PAX@Z" )() throw( ... );
extern "C" void __identifier( "??0WindModuleInfo@FXParticleSystem@@QAE@XZ" )() throw( ... );
// Retail's two tables hold different deleting destructors in the first slot.
extern "C" void __identifier( "??_GGen_dtor_005ecbe0@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "??_GGen_dtor_005ecc10@@UAEPAXI@Z" )() throw( ... );

class Thing;
class ModuleData;

class __declspec( novtable ) TransitionDamageFXShapePrimary005FEA50
{
public:
	__forceinline TransitionDamageFXShapePrimary005FEA50( Thing *thing, const ModuleData *data )
	{
		union { void ( *symbol )(); void ( TransitionDamageFXShapePrimary005FEA50::*member )( Thing *, const ModuleData * ); } call;
		call.symbol = &__identifier( "??0BfmeHolderCU@@QAE@PAPAVBfmeListCU@@PAX@Z" );
		( this->*call.member )( thing, data );
	}
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( primarySlot, TransitionDamageFXShapePrimary005FEA50, "??_GGen_dtor_005ecbe0@@UAEPAXI@Z" )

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

class __declspec( novtable ) TransitionDamageFXShapeMemberBase005FEA50
{
public:
	BFME_TABLE_BASE
	__forceinline TransitionDamageFXShapeMemberBase005FEA50()
	{
		union { void ( *symbol )(); void ( TransitionDamageFXShapeMemberBase005FEA50::*member )(); } call;
		call.symbol = &__identifier( "??0WindModuleInfo@FXParticleSystem@@QAE@XZ" );
		( this->*call.member )();
	}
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
	BFME_TABLE_SLOT( primarySlot, TransitionDamageFXShapePrimary005FEA50, "??_GGen_dtor_005ecc10@@UAEPAXI@Z" )
	virtual void shapeSlot() = 0;
};

TransitionDamageFXShape005FEA50::TransitionDamageFXShape005FEA50(
	Thing *thing, const ModuleData *moduleData )
	: TransitionDamageFXShapeBase005FEA50( thing, moduleData ) {}
