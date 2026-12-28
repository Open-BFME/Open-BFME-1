// cl: /DNDEBUG /MD /EHsc

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Render@DX8RigidFVFCategoryContainer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Add_Mesh@DX8RigidFVFCategoryContainer@@UAEXPAVMeshModelClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Log@DX8RigidFVFCategoryContainer@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?canFit@Rva00945A70Owner@@QAE_NPBURva00945A70Mesh@@@Z" )() throw( ... );
extern "C" void __identifier( "?Add_Delayed_Visible_Material_Pass@DX8RigidFVFCategoryContainer@@UAEXPAVMaterialPassClass@@PAVMeshClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Render_Delayed_Procedural_Material_Passes@DX8RigidFVFCategoryContainer@@UAEXXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/dx8renderer.h
class DX8RigidFVFCategoryContainer
{
	friend void forceDX8RigidFVFCategoryContainerDeletingDestructorCopy(const DX8RigidFVFCategoryContainer &that);
public:
	virtual ~DX8RigidFVFCategoryContainer();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( dX8RigidFVFCategoryContainerSlot01, DX8RigidFVFCategoryContainer, "?Render@DX8RigidFVFCategoryContainer@@UAEXXZ" )
	BFME_TABLE_SLOT( dX8RigidFVFCategoryContainerSlot02, DX8RigidFVFCategoryContainer, "?Add_Mesh@DX8RigidFVFCategoryContainer@@UAEXPAVMeshModelClass@@@Z" )
	BFME_TABLE_SLOT( dX8RigidFVFCategoryContainerSlot03, DX8RigidFVFCategoryContainer, "?Log@DX8RigidFVFCategoryContainer@@UAEX_N@Z" )
	BFME_TABLE_SLOT( dX8RigidFVFCategoryContainerSlot04, DX8RigidFVFCategoryContainer, "?canFit@Rva00945A70Owner@@QAE_NPBURva00945A70Mesh@@@Z" )
	BFME_TABLE_SLOT( dX8RigidFVFCategoryContainerSlot05, DX8RigidFVFCategoryContainer, "?Add_Delayed_Visible_Material_Pass@DX8RigidFVFCategoryContainer@@UAEXPAVMaterialPassClass@@PAVMeshClass@@@Z" )
	BFME_TABLE_SLOT( dX8RigidFVFCategoryContainerSlot06, DX8RigidFVFCategoryContainer, "?Render_Delayed_Procedural_Material_Passes@DX8RigidFVFCategoryContainer@@UAEXXZ" )
};


void Force_DX8RigidFVFCategoryContainer_Deleting_Destructor(DX8RigidFVFCategoryContainer *container)
{
	delete container;
}

// ~DX8RigidFVFCategoryContainer is matched out of line (dx8renderer.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceDX8RigidFVFCategoryContainerDeletingDestructorCopy(const DX8RigidFVFCategoryContainer &that)
{
	DX8RigidFVFCategoryContainer value(that);
}
