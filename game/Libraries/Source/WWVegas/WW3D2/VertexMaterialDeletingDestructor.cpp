// cl: /DNDEBUG /MD /EHsc

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GVertexMaterialClass@@UAEPAXI@Z" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/vertmaterial.h
class VertexMaterialClass
{
public:
	virtual ~VertexMaterialClass();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( vertexMaterialClassSlot01, VertexMaterialClass, "??_GVertexMaterialClass@@UAEPAXI@Z" )
};

__declspec(noinline) VertexMaterialClass::~VertexMaterialClass() {}

void Force_VertexMaterial_Deleting_Destructor(VertexMaterialClass *material)
{
	delete material;
}
