// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// Clean BFME layout for the RTS3DScene destructor at retail RVA 0x00713510.
// stlport

#define _STLP_NO_EXCEPTIONS 1
#include <vector>

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva007134D0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva007134F0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva007134E0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?draw@RTS3DScene@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "??_GRTS3DScene@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Add_Render_Object@SimpleSceneClass@@UAEXPAVRenderObjClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Remove_Render_Object@SimpleSceneClass@@UAEXPAVRenderObjClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Create_Iterator@SimpleSceneClass@@UAEPAVSceneIterator@@XZ" )() throw( ... );
extern "C" void __identifier( "?Destroy_Iterator@SimpleSceneClass@@UAEXPAVSceneIterator@@@Z" )() throw( ... );
extern "C" void __identifier( "?Set_Ambient_Light@SceneClass@@UAEXABVVector3@@@Z" )() throw( ... );
extern "C" void __identifier( "?Get_Ambient_Light@SceneClass@@UAEABVVector3@@XZ" )() throw( ... );
extern "C" void __identifier( "?Set_Fog_Enable@SceneClass@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?Get_Fog_Enable@SceneClass@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Set_Fog_Color@SceneClass@@UAEXABVVector3@@@Z" )() throw( ... );
extern "C" void __identifier( "?Get_Fog_Color@SceneClass@@UAEABVVector3@@XZ" )() throw( ... );
extern "C" void __identifier( "?Set_Fog_Range@SceneClass@@UAEXMM@Z" )() throw( ... );
extern "C" void __identifier( "?Get_Fog_Range@SceneClass@@UAEXPAM0@Z" )() throw( ... );
extern "C" void __identifier( "?Register@SimpleSceneClass@@UAEXPAVRenderObjClass@@W4RegType@SceneClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Unregister@SimpleSceneClass@@UAEXPAVRenderObjClass@@W4RegType@SceneClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Compute_Point_Visibility@SimpleSceneClass@@UAEMAAVRenderInfoClass@@ABVVector3@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva006FCBC0@SimpleSceneClass@@UAEHXZ" )() throw( ... );
extern "C" void __identifier( "?forwardBounds@SimpleSceneClass@@UAEXABURva00943FF0Bounds@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva009448D0@SimpleSceneClass@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?Save@SceneClass@@UAEXAAVChunkSaveClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Load@SceneClass@@UAEXAAVChunkLoadClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Render@RTS3DScene@@UAEXAAVRenderInfoClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Customized_Render@RTS3DScene@@UAEXAAVRenderInfoClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Pre_Render_Processing@SceneClass@@EAEXAAVRenderInfoClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Post_Render_Processing@SimpleSceneClass@@MAEXAAVRenderInfoClass@@@Z" )() throw( ... );
extern "C" void __identifier( "?Remove_All_Render_Objects@SimpleSceneClass@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Visibility_Check@RTS3DScene@@UAEXPAVCameraClass@@@Z" )() throw( ... );

struct SceneVectorElement
{
	int m_value;
};

template class _STL::vector<SceneVectorElement>;

class RefCountClass
{
public:
	virtual void Delete_This(void);

	void Release_Ref(void)
	{
		if (--NumRefs == 0)
			Delete_This();
	}

	int NumRefs;
};

class SimpleSceneClass
{
public:
	virtual ~SimpleSceneClass();

private:
	unsigned char m_pad[0x104];
public:
	BFME_TABLE_BASE
	virtual void simpleSceneClassSlot01() = 0;
	virtual void simpleSceneClassSlot02() = 0;
	virtual void simpleSceneClassSlot03() = 0;
	virtual void simpleSceneClassSlot04() = 0;
	virtual void simpleSceneClassSlot05() = 0;
	virtual void simpleSceneClassSlot06() = 0;
	virtual void simpleSceneClassSlot07() = 0;
	virtual void simpleSceneClassSlot08() = 0;
	virtual void simpleSceneClassSlot09() = 0;
	virtual void simpleSceneClassSlot10() = 0;
	virtual void simpleSceneClassSlot11() = 0;
	virtual void simpleSceneClassSlot12() = 0;
	virtual void simpleSceneClassSlot13() = 0;
	virtual void simpleSceneClassSlot14() = 0;
	virtual void simpleSceneClassSlot15() = 0;
	virtual void simpleSceneClassSlot16() = 0;
	virtual void simpleSceneClassSlot17() = 0;
	virtual void simpleSceneClassSlot18() = 0;
	virtual void simpleSceneClassSlot19() = 0;
	virtual void simpleSceneClassSlot20() = 0;
	virtual void simpleSceneClassSlot21() = 0;
	virtual void simpleSceneClassSlot22() = 0;
	virtual void simpleSceneClassSlot23() = 0;
	virtual void simpleSceneClassSlot24() = 0;
	virtual void simpleSceneClassSlot25() = 0;
	virtual void simpleSceneClassSlot26() = 0;
	virtual void simpleSceneClassSlot27() = 0;
};

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();

private:
	unsigned char m_name[4];
public:
	BFME_TABLE_BASE
	virtual void subsystemInterfaceSlot01() = 0;
	virtual void subsystemInterfaceSlot02() = 0;
	virtual void subsystemInterfaceSlot03() = 0;
	virtual void subsystemInterfaceSlot04() = 0;
	virtual void subsystemInterfaceSlot05() = 0;
	virtual void subsystemInterfaceSlot06() = 0;
	virtual void subsystemInterfaceSlot07() = 0;
	virtual void subsystemInterfaceSlot08() = 0;
};

class BfmeRefSceneList
{
public:
	virtual ~BfmeRefSceneList();

private:
	unsigned char m_nodes[0x14];
};

class Gen_uw_0094a880
{
public:
	~Gen_uw_0094a880();

private:
	unsigned char m_data[0x228];
};

class RTS3DScene : public SimpleSceneClass, public SubsystemInterface
{
public:
	virtual ~RTS3DScene();

private:
	BfmeRefSceneList m_dynamicLightList;
	unsigned char m_header[4];
	RefCountClass *m_globalLight[4];
	RefCountClass *m_scratchLight;
	unsigned char m_infantryAmbient[0xc];
	RefCountClass *m_infantryLight[4];
	int m_numGlobalLights;
	Gen_uw_0094a880 m_defaultLightEnvironment;
	Gen_uw_0094a880 m_foggedLightEnvironment;
	Gen_uw_0094a880 m_ambientLightEnvironment;
	unsigned char m_passFlag;
	unsigned char m_passPad[3];
	RefCountClass *m_shroudMaterialPass;
	RefCountClass *m_maskMaterialPass;
	RefCountClass *m_heatVisionMaterialPass;
	RefCountClass *m_occludedMaterialPass[32];
	int m_occludedObjectsCount;
	int m_potentialOccludersCount;
	void **m_translucentObjectsBuffer;
	void *m_reserved;
	void *m_potentialOccluders;
	void *m_potentialOccludees;
	void *m_nonOccludersOrOccludees;
	int m_translucentObjectsCount;
	int m_occludedObjectsCapacity;
	int m_nonOccluderOrOccludeeCount;
	_STL::vector<SceneVectorElement> m_sceneVector;
	void *m_camera;
public:
	BFME_TABLE_SLOT( simpleSceneClassSlot01, SimpleSceneClass, "??_GRTS3DScene@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot02, SimpleSceneClass, "?Add_Render_Object@SimpleSceneClass@@UAEXPAVRenderObjClass@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot03, SimpleSceneClass, "?Remove_Render_Object@SimpleSceneClass@@UAEXPAVRenderObjClass@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot04, SimpleSceneClass, "?Create_Iterator@SimpleSceneClass@@UAEPAVSceneIterator@@XZ" )
	BFME_TABLE_SLOT( simpleSceneClassSlot05, SimpleSceneClass, "?Destroy_Iterator@SimpleSceneClass@@UAEXPAVSceneIterator@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot06, SimpleSceneClass, "?Set_Ambient_Light@SceneClass@@UAEXABVVector3@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot07, SimpleSceneClass, "?Get_Ambient_Light@SceneClass@@UAEABVVector3@@XZ" )
	BFME_TABLE_SLOT( simpleSceneClassSlot08, SimpleSceneClass, "?Set_Fog_Enable@SceneClass@@UAEX_N@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot09, SimpleSceneClass, "?Get_Fog_Enable@SceneClass@@UAE_NXZ" )
	BFME_TABLE_SLOT( simpleSceneClassSlot10, SimpleSceneClass, "?Set_Fog_Color@SceneClass@@UAEXABVVector3@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot11, SimpleSceneClass, "?Get_Fog_Color@SceneClass@@UAEABVVector3@@XZ" )
	BFME_TABLE_SLOT( simpleSceneClassSlot12, SimpleSceneClass, "?Set_Fog_Range@SceneClass@@UAEXMM@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot13, SimpleSceneClass, "?Get_Fog_Range@SceneClass@@UAEXPAM0@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot14, SimpleSceneClass, "?Register@SimpleSceneClass@@UAEXPAVRenderObjClass@@W4RegType@SceneClass@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot15, SimpleSceneClass, "?Unregister@SimpleSceneClass@@UAEXPAVRenderObjClass@@W4RegType@SceneClass@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot16, SimpleSceneClass, "?Compute_Point_Visibility@SimpleSceneClass@@UAEMAAVRenderInfoClass@@ABVVector3@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot17, SimpleSceneClass, "?rva006FCBC0@SimpleSceneClass@@UAEHXZ" )
	BFME_TABLE_SLOT( simpleSceneClassSlot18, SimpleSceneClass, "?forwardBounds@SimpleSceneClass@@UAEXABURva00943FF0Bounds@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot19, SimpleSceneClass, "?rva009448D0@SimpleSceneClass@@UAEXI@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot20, SimpleSceneClass, "?Save@SceneClass@@UAEXAAVChunkSaveClass@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot21, SimpleSceneClass, "?Load@SceneClass@@UAEXAAVChunkLoadClass@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot22, SimpleSceneClass, "?Render@RTS3DScene@@UAEXAAVRenderInfoClass@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot23, SimpleSceneClass, "?Customized_Render@RTS3DScene@@UAEXAAVRenderInfoClass@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot24, SimpleSceneClass, "?Pre_Render_Processing@SceneClass@@EAEXAAVRenderInfoClass@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot25, SimpleSceneClass, "?Post_Render_Processing@SimpleSceneClass@@MAEXAAVRenderInfoClass@@@Z" )
	BFME_TABLE_SLOT( simpleSceneClassSlot26, SimpleSceneClass, "?Remove_All_Render_Objects@SimpleSceneClass@@UAEXXZ" )
	BFME_TABLE_SLOT( simpleSceneClassSlot27, SimpleSceneClass, "?Visibility_Check@RTS3DScene@@UAEXPAVCameraClass@@@Z" )
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot01, SubsystemInterface, "?Rva007134D0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot04, SubsystemInterface, "?Rva007134F0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot05, SubsystemInterface, "?Rva007134E0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot07, SubsystemInterface, "?draw@RTS3DScene@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

RTS3DScene::~RTS3DScene()
{
	for (int i = 0; i < 4; ++i)
	{
		if (m_globalLight[i])
		{
			m_globalLight[i]->Release_Ref();
			m_globalLight[i] = 0;
		}
		if (m_infantryLight[i])
		{
			m_infantryLight[i]->Release_Ref();
			m_infantryLight[i] = 0;
		}
	}

	if (m_scratchLight)
	{
		m_scratchLight->Release_Ref();
		m_scratchLight = 0;
	}

	if (m_shroudMaterialPass)
	{
		m_shroudMaterialPass->Release_Ref();
		m_shroudMaterialPass = 0;
	}
	if (m_maskMaterialPass)
	{
		m_maskMaterialPass->Release_Ref();
		m_maskMaterialPass = 0;
	}
	if (m_heatVisionMaterialPass)
	{
		m_heatVisionMaterialPass->Release_Ref();
		m_heatVisionMaterialPass = 0;
	}

	if (m_translucentObjectsBuffer)
		delete [] m_translucentObjectsBuffer;
	if (m_nonOccludersOrOccludees)
		delete [] m_nonOccludersOrOccludees;
	if (m_potentialOccludees)
		delete [] m_potentialOccludees;
	if (m_potentialOccluders)
		delete [] m_potentialOccluders;

	for (int i = 0; i < 32; ++i)
	{
		if (m_occludedMaterialPass[i])
		{
			m_occludedMaterialPass[i]->Release_Ref();
			m_occludedMaterialPass[i] = 0;
		}
	}
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:??1Gen_uw_0094a880@@QAE@XZ=?m@Gen_0094a880@@QAEXXZ")
