#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Render@DX8SkinFVFCategoryContainer@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAddMeshERF@BfmeContainerERF@@UAEXPAVBfmeMeshERF@@@Z" )() throw( ... );
extern "C" void __identifier( "?Log@DX8SkinFVFCategoryContainer@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?Check_If_Mesh_Fits@DX8SkinFVFCategoryContainer@@UAE_NPAVMeshModelClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Add_Visible_Material_Pass@DX8FVFCategoryContainer@@QAEXPAVMaterialPassClass@@PAVMeshClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva009471D0Empty@@YAXXZ" )() throw( ... );

// ??0Rva00947170SkinContainer@@QAE@_N0@Z
// cl: /DNDEBUG /MD /EHsc
class DX8FVFCategoryContainer {
public:
	DX8FVFCategoryContainer(unsigned int fvf, bool sorting);
	virtual ~DX8FVFCategoryContainer();
	char m_body[0xf0 - 4];
public:
	BFME_TABLE_BASE
	virtual void dX8FVFCategoryContainerSlot01() = 0;
	virtual void dX8FVFCategoryContainerSlot02() = 0;
	virtual void dX8FVFCategoryContainerSlot03() = 0;
	virtual void dX8FVFCategoryContainerSlot04() = 0;
	virtual void dX8FVFCategoryContainerSlot05() = 0;
	virtual void dX8FVFCategoryContainerSlot06() = 0;
};
class Rva00947170SkinContainer : public DX8FVFCategoryContainer {
public:
	int m_f0;
	int m_f4;
	int m_f8;
	int m_fc;
	bool m_skinned;
	Rva00947170SkinContainer(bool sorting, bool skinned);
public:
	BFME_TABLE_SLOT( dX8FVFCategoryContainerSlot01, DX8FVFCategoryContainer, "?Render@DX8SkinFVFCategoryContainer@@UAEXXZ" )
	BFME_TABLE_SLOT( dX8FVFCategoryContainerSlot02, DX8FVFCategoryContainer, "?bfmeAddMeshERF@BfmeContainerERF@@UAEXPAVBfmeMeshERF@@@Z" )
	BFME_TABLE_SLOT( dX8FVFCategoryContainerSlot03, DX8FVFCategoryContainer, "?Log@DX8SkinFVFCategoryContainer@@UAEX_N@Z" )
	BFME_TABLE_SLOT( dX8FVFCategoryContainerSlot04, DX8FVFCategoryContainer, "?Check_If_Mesh_Fits@DX8SkinFVFCategoryContainer@@UAE_NPAVMeshModelClass@@@Z" )
	BFME_TABLE_SLOT( dX8FVFCategoryContainerSlot05, DX8FVFCategoryContainer, "?Add_Visible_Material_Pass@DX8FVFCategoryContainer@@QAEXPAVMaterialPassClass@@PAVMeshClass@@@Z" )
	BFME_TABLE_SLOT( dX8FVFCategoryContainerSlot06, DX8FVFCategoryContainer, "?Rva009471D0Empty@@YAXXZ" )
};
Rva00947170SkinContainer::Rva00947170SkinContainer(bool sorting, bool skinned)
	: DX8FVFCategoryContainer(skinned ? 0x252 : 0x112, sorting),
	m_f0(0), m_f4(0), m_f8(0), m_fc(0), m_skinned(skinned)
{
}
