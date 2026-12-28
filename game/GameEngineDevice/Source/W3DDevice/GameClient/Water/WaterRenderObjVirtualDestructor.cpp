// cl: /O2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// WaterRenderObjClass::~WaterRenderObjClass, retail 0x007A5D10 (784 bytes).
// The body stores the primary vtable 0x01128148 that the exact constructor
// (0x007A46E0) installs, and the scalar deleting destructor (0x007A60F0)
// reaches it through ILT 0x00032DCB.  Its 10-state unwind map is the
// constructor's in reverse: RenderObjClass base, the three texture handles at
// +0xe4/+0x24c/+0x2a8, the list at +0x2ac, the sky name at +0x2c8, the five
// names at +0x2cc and the six settings at +0x2e0, then the body and its DX8
// lock guard.  The body is the Zero Hour destructor (W3DWater.cpp) with BFME's
// additions: the TheSkyboxTextureSets entries are deleted after
// ReleaseResources, and the owned-object list at +0x2ac is emptied last.

void __cdecl operator delete[]( void * ) throw();
void __cdecl operator delete( void * ) throw();
#include <list>
#include <hash_map>

#include "../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GRefCountClass@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GVertexMaterialClass@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Add@RenderObjClass@@UAEXPAVSceneClass@@@Z")() throw(...);
extern "C" void __identifier("?Add_Sub_Object_To_Bone@RenderObjClass@@UAEHPAV1@PBDPBVVector3@@@Z")() throw(...);
extern "C" void __identifier("?Calculate_Cost_Value_Arrays@RenderObjClass@@UBEHMPAM0@Z")() throw(...);
extern "C" void __identifier("?Control_Bone@RenderObjClass@@UAEXHABVMatrix3D@@_N@Z")() throw(...);
extern "C" void __identifier("?Create_Decal@RenderObjClass@@UAEXPAVDecalGeneratorClass@@_N@Z")() throw(...);
extern "C" void __identifier("?Get_Bone_Transform@RenderObjClass@@UAEABVMatrix3D@@H@Z")() throw(...);
extern "C" void __identifier("?Get_Bone_Transform@RenderObjClass@@UAEABVMatrix3D@@PBD@Z")() throw(...);
extern "C" void __identifier("?Get_Bounding_Box@RenderObjClass@@UBEABVAABoxClass@@XZ")() throw(...);
extern "C" void __identifier("?Get_Bounding_Sphere@RenderObjClass@@UBEABVSphereClass@@XZ")() throw(...);
extern "C" void __identifier("?Get_Collision_Type@RenderObjClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?Get_Cost@RenderObjClass@@UBEMXZ")() throw(...);
extern "C" void __identifier("?Get_Current_LOD@RenderObjClass@@UAEPAV1@XZ")() throw(...);
extern "C" void __identifier("?Get_Name@RenderObjClass@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Get_Native_Screen_Size@RenderObjClass@@UBEMXZ")() throw(...);
extern "C" void __identifier("?Get_Obj_Space_Bounding_Box@WaterRenderObjClass@@UBEXAAVAABoxClass@@@Z")() throw(...);
extern "C" void __identifier("?Get_Obj_Space_Bounding_Sphere@WaterRenderObjClass@@UBEXAAVSphereClass@@@Z")() throw(...);
extern "C" void __identifier("?Get_Scene@RenderObjClass@@UAEPAVSceneClass@@XZ")() throw(...);
extern "C" void __identifier("?Get_Screen_Size@RenderObjClass@@UAEMAAVCameraClass@@@Z")() throw(...);
extern "C" void __identifier("?Get_Snap_Point@RenderObjClass@@UAEXHPAVVector3@@@Z")() throw(...);
extern "C" void __identifier("?Get_Sub_Object_By_Name@RenderObjClass@@UBEPAV1@PBDPAH@Z")() throw(...);
extern "C" void __identifier("?IgnoreThreeArgumentsReturnZeroAlternateThunk@@YGHHHH@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Intersect@RenderObjClass@@UAE_NPAVIntersectionClass@@PAVIntersectionResultClass@@@Z")() throw(...);
extern "C" void __identifier("?Intersect_Sphere@RenderObjClass@@UAE_NPAVIntersectionClass@@PAVIntersectionResultClass@@@Z")() throw(...);
extern "C" void __identifier("?Intersect_Sphere_Quick@RenderObjClass@@UAE_NPAVIntersectionClass@@PAVIntersectionResultClass@@@Z")() throw(...);
extern "C" void __identifier("?Is_Additive@RenderObjClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?Is_Alpha@RenderObjClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?Is_Animation_Hidden@RenderObjClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?Is_Complete@RenderObjClass@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?Is_Force_Visible@RenderObjClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?Is_Hidden@RenderObjClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?Is_In_Scene@RenderObjClass@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?Is_Not_Hidden_At_All@RenderObjClass@@UAEHXZ")() throw(...);
extern "C" void __identifier("?Is_Really_Visible@RenderObjClass@@UAEHXZ")() throw(...);
extern "C" void __identifier("?Is_Translucent@RenderObjClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?Notify_Added@RenderObjClass@@UAEXPAVSceneClass@@@Z")() throw(...);
extern "C" void __identifier("?Notify_Removed@RenderObjClass@@UAEXPAVSceneClass@@@Z")() throw(...);
extern "C" void __identifier("?Remove@RenderObjClass@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Remove_Sub_Objects_From_Bone@RenderObjClass@@UAEHH@Z")() throw(...);
extern "C" void __identifier("?Remove_Sub_Objects_From_Bone@RenderObjClass@@UAEHPBD@Z")() throw(...);
extern "C" void __identifier("?Render@WaterRenderObjClass@@UAEXAAVRenderInfoClass@@@Z")() throw(...);
extern "C" void __identifier("?Rva006CF330Zero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva006CF340Zero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva006CF430Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva006CF530@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva006CF560@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva006CF580Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva006CF590GetFloat@@YAMXZ")() throw(...);
extern "C" void __identifier("?Rva006CF5A0GetFloat@@YAMXZ")() throw(...);
extern "C" void __identifier("?Rva006CF9B0Pop4@@YGXPAX@Z")() throw(...);
extern "C" void __identifier("?Rva00725FB0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Scale@RenderObjClass@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?Set_Additive@RenderObjClass@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?Set_Alpha@RenderObjClass@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?Set_Animation@RenderObjClass@@UAEXPAVHAnimClass@@MH@Z")() throw(...);
extern "C" void __identifier("?Set_Animation_Hidden@RenderObjClass@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?Set_Collision_Type@RenderObjClass@@UAEXH_N@Z")() throw(...);
extern "C" void __identifier("?Set_Container@RenderObjClass@@UAEXPAV1@@Z")() throw(...);
extern "C" void __identifier("?Set_Force_Visible@RenderObjClass@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?Set_Hidden@RenderObjClass@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?Set_LOD_Bias@RenderObjClass@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?Set_Native_Screen_Size@RenderObjClass@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?Set_ObjectScale@RenderObjClass@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?Set_Position@RenderObjClass@@UAEXABVVector3@@@Z")() throw(...);
extern "C" void __identifier("?Set_Transform@RenderObjClass@@UAEXABVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?Set_Translucent@RenderObjClass@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?Set_User_Data@RenderObjClass@@UAEXPAX_N@Z")() throw(...);
extern "C" void __identifier("?Set_Visible@RenderObjClass@@UAEXHH@Z")() throw(...);
extern "C" void __identifier("?Update_Cached_Bounding_Volumes@RenderObjClass@@MBEXXZ")() throw(...);
extern "C" void __identifier("?Update_Sub_Object_Bits@RenderObjClass@@MAEXXZ")() throw(...);
extern "C" void __identifier("?Update_Sub_Object_Transforms@RenderObjClass@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Validate_Transform@RenderObjClass@@UBEXXZ")() throw(...);
extern "C" void __identifier("?_bfme_ro_flag109@RenderObjClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?_bfme_ro_flag110@RenderObjClass@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?_bfme_ro_flag111@RenderObjClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?_bfme_ro_flag112@RenderObjClass@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?_bfme_ro_flag113@RenderObjClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?_bfme_ro_flag114@RenderObjClass@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?_bfme_ro_flag115@RenderObjClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?_bfme_ro_flag116@RenderObjClass@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?_bfme_ro_get_8c@RenderObjClass@@UBEMXZ")() throw(...);
extern "C" void __identifier("?_bfme_ro_get_98@RenderObjClass@@UBEMXZ")() throw(...);
extern "C" void __identifier("?_bfme_ro_set_8c@RenderObjClass@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?_bfme_ro_set_98@RenderObjClass@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?_bfme_ro_v28@RenderObjClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?_bfme_ro_v40@RenderObjClass@@UAEXXZ")() throw(...);
extern "C" void __identifier("?b_006cf350@@YAXXZ")() throw(...);
extern "C" void __identifier("?body@Rva0091F9B0Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?d_006cf4f0@@YGXPAX00@Z")() throw(...);
extern "C" void __identifier("?d_006cf570@@YAXXZ")() throw(...);
extern "C" void __identifier("?get@Rva0079E6E0@@QBEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva0079E6F0@@QBEHXZ")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?getBaseModelName@Rva006CF310RenderObjClass@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?getBuildSubTask@DozerAIUpdate@@UAE?AW4DozerBuildSubTask@@XZ")() throw(...);
extern "C" void __identifier("?getCount@MultiIniFieldParse@@QBEHXZ")() throw(...);
extern "C" void __identifier("?handle@Rva007A4AD0@@W3AEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF300Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF320Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF450Owner@@QAEXHHHHH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF460Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF4C0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF4D0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF510Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF5B0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF9C0Owner@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?isCurrentlyPlaying@AudioManager@@UAE_NI@Z")() throw(...);
extern "C" void __identifier("?isVisible@RenderObjVisibleShim@@QBEHXZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@WaterRenderObjClass@@MAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_006cf3f0@@QAEHH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_006cf480@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_006cf490@@QAEHH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_006cf520@@QAE_NH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_006cf5c0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_006cf600@@QAEHXZ")() throw(...);
extern "C" void __identifier("?name@Rva007A4AC0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?parseNoLogOrCrash@@YAHQAPADH@Z")() throw(...);
extern "C" void __identifier("?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z")() throw(...);
extern "C" void __identifier("?setBuildSubTask@DozerAIUpdate@@UAEXW4DozerBuildSubTask@@@Z")() throw(...);
extern "C" void __identifier("?value@Rva006CF2D0Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva006CF2E0Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva006CF390Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva006CF470Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva006CF500Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva006CF620Owner@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva006CF630Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?xfer@WaterRenderObjClass@@MAEXPAVXfer@@@Z")() throw(...);

template <typename T>
class StringBase
{
	friend class AsciiString;

public:
	const T *str() const { return m_data ? m_data->data : ""; }
	void clear() { releaseBuffer(); }

private:
	StringBase() : m_data( 0 ) {}
	StringBase( const StringBase<T> &src );
	~StringBase() { releaseBuffer(); }

	void releaseBuffer();

	struct Header
	{
		int ref_count;
		unsigned short length;
		unsigned short capacity;
		T data[ 1 ];
	};

	Header *m_data;
};

class AsciiString : public StringBase<char>
{
public:
	AsciiString() {}
	AsciiString( const AsciiString &that ) : StringBase<char>( that ) {}
	~AsciiString() {}
};

namespace rts
{
	template <typename T> struct hash;
	template <typename T> struct equal_to;

	template <> struct hash<AsciiString>
	{
		size_t operator()( AsciiString ast ) const
		{
			_STL::hash<const char *> tmp;
			return tmp( (const char *)ast.str() );
		}
	};

	template <> struct equal_to<AsciiString>
	{
		bool operator()( const AsciiString &left, const AsciiString &right ) const;
	};
}

class SkyboxTextureSet
{
public:
	virtual ~SkyboxTextureSet();
};

typedef _STL::hash_map< AsciiString, SkyboxTextureSet *, rts::hash<AsciiString>,
	rts::equal_to<AsciiString> > SkyboxTextureSetMap;

extern SkyboxTextureSetMap TheSkyboxTextureSets;

template <class T> class OVERRIDE
{
public:
	OVERRIDE &operator=( const T *overridable )
	{
		m_overridable = overridable;
		return *this;
	}
	const T *getNonOverloadedPointer() const { return m_overridable; }

private:
	const T *m_overridable;
};

class WaterTransparencySetting
{
public:
	virtual ~WaterTransparencySetting();
	void deleteInstance() { delete this; }
};

extern OVERRIDE<WaterTransparencySetting> TheWaterTransparency;

class WaterSetting
{
public:
	void *m_vtable;
	AsciiString m_skyTextureFile;
	AsciiString m_waterTextureFile;
	unsigned char m_rest[ 0x7c - 0x0c ];
};

extern WaterSetting WaterSettings[];

enum { WATER_SETTING_COUNT = 6 };

void W3DRadarResetLock( void );
// Retail 0x00905B10 returns char; this cleanup ignores the result.
char bfmeUnlock1179( void );

class WaterDestructorGuard
{
public:
	~WaterDestructorGuard( void )
	{
		bfmeUnlock1179();
	}
};

class BfmeBaseVUQ
{
public:
	virtual ~BfmeBaseVUQ() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class RefCountClass
{
public:
	virtual void Delete_This( void );

	void Release_Ref( void )
	{
		NumRefs--;
		if( NumRefs == 0 )
			Delete_This();
	}

	int NumRefs;
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table2Slot01, RefCountClass, "??_GRefCountClass@@MAEPAXI@Z" )
};

class MultiListObjectClass
{
public:
	virtual ~MultiListObjectClass( void );

	void *ListNode;
};

class RenderObjClass : public RefCountClass, public MultiListObjectClass
{
public:
	virtual ~RenderObjClass( void );

	unsigned char m_renderObjData[ 0xc8 - 0x10 ];
};

class VertexMaterialClass : public RefCountClass
{
public:
	BFME_TABLE_SLOT( table2Slot01, RefCountClass, "??_GVertexMaterialClass@@UAEPAXI@Z" )
};

class LightClass : public RenderObjClass
{
};

class TextureClass
{
public:
	void Release_Ref( void );
};

// The handle the constructor zero-initialises at +0xe4, +0x24c and +0x2a8.
class BfmeHandleCX
{
public:
	~BfmeHandleCX( void )
	{
		if( m_handle )
			m_handle->Release_Ref();
	}

private:
	TextureClass *m_handle;
};

class WaterTracksRenderSystem
{
public:
	~WaterTracksRenderSystem( void );
};

class WaterGridRef;

struct WaterMeshData;

struct ListSlot4
{
	void *dummy;
};

#define REF_PTR_RELEASE( x ) { if( x ) { x->Release_Ref(); x = 0; } }

class WaterRenderObjClass : public BfmeBaseVUQ, public RenderObjClass
{
public:
	struct Setting
	{
		~Setting( void );

		void *skyTexture;
		void *waterTexture;
		unsigned char m_pad[ 0x30 - 8 ];
	};

	virtual ~WaterRenderObjClass( void );

private:
	WaterGridRef *m_indexBuffer;					// +0xcc
	unsigned long m_d0;
	unsigned long m_d4;
	VertexMaterialClass *m_vertexMaterialClass;	// +0xd8
	VertexMaterialClass *m_meshVertexMaterialClass;	// +0xdc
	LightClass *m_meshLight;						// +0xe0
	BfmeHandleCX m_e4Handle;						// +0xe4
	unsigned char m_beforeReflection[ 0x24c - 0xe8 ];
	BfmeHandleCX m_reflectionHandle;				// +0x24c
	RenderObjClass *m_skyBox;						// +0x250
	WaterTracksRenderSystem *m_waterTrackSystem;	// +0x254
	WaterMeshData *m_meshData;						// +0x258
	int m_meshDataSize;								// +0x25c
	unsigned char m_before2a8[ 0x2a8 - 0x260 ];
	BfmeHandleCX m_2a8Handle;						// +0x2a8
	_STL::list<ListSlot4> m_at2ac;					// +0x2ac
	unsigned char m_before2c8[ 0x2c8 - 0x2b0 ];
	AsciiString m_sky;								// +0x2c8
	AsciiString m_names[ 5 ];						// +0x2cc
	Setting m_settings[ 6 ];						// +0x2e0
	int m_400;
	unsigned char m_tail[ 0x11c ];
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseVUQ, "?loadPostProcess@WaterRenderObjClass@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVUQ, "?name@Rva007A4AC0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVUQ, "?xfer@WaterRenderObjClass@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( table2Slot01, RefCountClass, "?handle@Rva007A4AD0@@W3AEXXZ" )
	BFME_TABLE_SLOT( table2Slot02, RefCountClass, "?get@Rva0079E6F0@@QBEHXZ" )
	BFME_TABLE_SLOT( table2Slot03, RefCountClass, "?get@Rva0079E6E0@@QBEHXZ" )
	BFME_TABLE_SLOT( table2Slot04, RefCountClass, "?value@Rva006CF2E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot05, RefCountClass, "?value@Rva006CF2D0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot06, RefCountClass, "?Get_Name@RenderObjClass@@UBEPBDXZ" )
	BFME_TABLE_SLOT( table2Slot07, RefCountClass, "?invoke@Rva006CF300Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot08, RefCountClass, "?getBaseModelName@Rva006CF310RenderObjClass@@UBEPBDXZ" )
	BFME_TABLE_SLOT( table2Slot09, RefCountClass, "?invoke@Rva006CF320Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot10, RefCountClass, "?Rva006CF330Zero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot11, RefCountClass, "?Rva006CF340Zero@@YAHXZ" )
	BFME_TABLE_SLOT( table2Slot12, RefCountClass, "?Render@WaterRenderObjClass@@UAEXAAVRenderInfoClass@@@Z" )
	BFME_TABLE_SLOT( table2Slot13, RefCountClass, "?Rva00725FB0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot14, RefCountClass, "?b_006cf350@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot15, RefCountClass, "?Add@RenderObjClass@@UAEXPAVSceneClass@@@Z" )
	BFME_TABLE_SLOT( table2Slot16, RefCountClass, "?Remove@RenderObjClass@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot17, RefCountClass, "?Get_Scene@RenderObjClass@@UAEPAVSceneClass@@XZ" )
	BFME_TABLE_SLOT( table2Slot18, RefCountClass, "?getCount@MultiIniFieldParse@@QBEHXZ" )
	BFME_TABLE_SLOT( table2Slot19, RefCountClass, "?Set_Container@RenderObjClass@@UAEXPAV1@@Z" )
	BFME_TABLE_SLOT( table2Slot20, RefCountClass, "?Validate_Transform@RenderObjClass@@UBEXXZ" )
	BFME_TABLE_SLOT( table2Slot21, RefCountClass, "?Set_Transform@RenderObjClass@@UAEXABVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( table2Slot22, RefCountClass, "?Set_Position@RenderObjClass@@UAEXABVVector3@@@Z" )
	BFME_TABLE_SLOT( table2Slot23, RefCountClass, "?_bfme_ro_set_98@RenderObjClass@@UAEXM@Z" )
	BFME_TABLE_SLOT( table2Slot24, RefCountClass, "?_bfme_ro_get_98@RenderObjClass@@UBEMXZ" )
	BFME_TABLE_SLOT( table2Slot25, RefCountClass, "?Notify_Added@RenderObjClass@@UAEXPAVSceneClass@@@Z" )
	BFME_TABLE_SLOT( table2Slot26, RefCountClass, "?Notify_Removed@RenderObjClass@@UAEXPAVSceneClass@@@Z" )
	BFME_TABLE_SLOT( table2Slot27, RefCountClass, "?value@Rva006CF390Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot28, RefCountClass, "?_bfme_ro_v28@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( table2Slot29, RefCountClass, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( table2Slot30, RefCountClass, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( table2Slot31, RefCountClass, "?Get_Sub_Object_By_Name@RenderObjClass@@UBEPAV1@PBDPAH@Z" )
	BFME_TABLE_SLOT( table2Slot32, RefCountClass, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( table2Slot33, RefCountClass, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( table2Slot34, RefCountClass, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( table2Slot35, RefCountClass, "?m@Gen_006cf3f0@@QAEHH@Z" )
	BFME_TABLE_SLOT( table2Slot36, RefCountClass, "?Add_Sub_Object_To_Bone@RenderObjClass@@UAEHPAV1@PBDPBVVector3@@@Z" )
	BFME_TABLE_SLOT( table2Slot37, RefCountClass, "?IgnoreThreeArgumentsReturnZeroAlternateThunk@@YGHHHH@Z" )
	BFME_TABLE_SLOT( table2Slot38, RefCountClass, "?Remove_Sub_Objects_From_Bone@RenderObjClass@@UAEHPBD@Z" )
	BFME_TABLE_SLOT( table2Slot39, RefCountClass, "?Remove_Sub_Objects_From_Bone@RenderObjClass@@UAEHH@Z" )
	BFME_TABLE_SLOT( table2Slot40, RefCountClass, "?_bfme_ro_v40@RenderObjClass@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot41, RefCountClass, "?Update_Sub_Object_Transforms@RenderObjClass@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot42, RefCountClass, "?invoke@Rva006CF460Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot43, RefCountClass, "?invoke@Rva006CF450Owner@@QAEXHHHHH@Z" )
	BFME_TABLE_SLOT( table2Slot44, RefCountClass, "?Set_Animation@RenderObjClass@@UAEXPAVHAnimClass@@MH@Z" )
	BFME_TABLE_SLOT( table2Slot45, RefCountClass, "?Rva006CF430Noop@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot46, RefCountClass, "?value@Rva006CF470Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot47, RefCountClass, "?m@Gen_006cf480@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot48, RefCountClass, "?m@Gen_006cf490@@QAEHH@Z" )
	BFME_TABLE_SLOT( table2Slot49, RefCountClass, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( table2Slot50, RefCountClass, "?Get_Bone_Transform@RenderObjClass@@UAEABVMatrix3D@@H@Z" )
	BFME_TABLE_SLOT( table2Slot51, RefCountClass, "?Get_Bone_Transform@RenderObjClass@@UAEABVMatrix3D@@PBD@Z" )
	BFME_TABLE_SLOT( table2Slot52, RefCountClass, "?isCurrentlyPlaying@AudioManager@@UAE_NI@Z" )
	BFME_TABLE_SLOT( table2Slot53, RefCountClass, "?invoke@Rva006CF4C0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot54, RefCountClass, "?invoke@Rva006CF4D0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot55, RefCountClass, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( table2Slot56, RefCountClass, "?d_006cf4f0@@YGXPAX00@Z" )
	BFME_TABLE_SLOT( table2Slot57, RefCountClass, "?value@Rva006CF500Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot58, RefCountClass, "?invoke@Rva006CF510Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot59, RefCountClass, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( table2Slot60, RefCountClass, "?m@Gen_006cf520@@QAE_NH@Z" )
	BFME_TABLE_SLOT( table2Slot61, RefCountClass, "?Intersect@RenderObjClass@@UAE_NPAVIntersectionClass@@PAVIntersectionResultClass@@@Z" )
	BFME_TABLE_SLOT( table2Slot62, RefCountClass, "?Intersect_Sphere@RenderObjClass@@UAE_NPAVIntersectionClass@@PAVIntersectionResultClass@@@Z" )
	BFME_TABLE_SLOT( table2Slot63, RefCountClass, "?Intersect_Sphere_Quick@RenderObjClass@@UAE_NPAVIntersectionClass@@PAVIntersectionResultClass@@@Z" )
	BFME_TABLE_SLOT( table2Slot64, RefCountClass, "?Get_Bounding_Sphere@RenderObjClass@@UBEABVSphereClass@@XZ" )
	BFME_TABLE_SLOT( table2Slot65, RefCountClass, "?Get_Bounding_Box@RenderObjClass@@UBEABVAABoxClass@@XZ" )
	BFME_TABLE_SLOT( table2Slot66, RefCountClass, "?Get_Obj_Space_Bounding_Sphere@WaterRenderObjClass@@UBEXAAVSphereClass@@@Z" )
	BFME_TABLE_SLOT( table2Slot67, RefCountClass, "?Get_Obj_Space_Bounding_Box@WaterRenderObjClass@@UBEXAAVAABoxClass@@@Z" )
	BFME_TABLE_SLOT( table2Slot68, RefCountClass, "?Rva006CF530@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot69, RefCountClass, "?_bfme_ro_set_8c@RenderObjClass@@UAEXM@Z" )
	BFME_TABLE_SLOT( table2Slot70, RefCountClass, "?_bfme_ro_get_8c@RenderObjClass@@UBEMXZ" )
	BFME_TABLE_SLOT( table2Slot71, RefCountClass, "?body@Rva0091F9B0Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot72, RefCountClass, "?Rva006CF560@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot73, RefCountClass, "?d_006cf570@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot74, RefCountClass, "?Rva006CF580Noop@@YAXXZ" )
	BFME_TABLE_SLOT( table2Slot75, RefCountClass, "?Get_Cost@RenderObjClass@@UBEMXZ" )
	BFME_TABLE_SLOT( table2Slot76, RefCountClass, "?Rva006CF590GetFloat@@YAMXZ" )
	BFME_TABLE_SLOT( table2Slot77, RefCountClass, "?Rva006CF5A0GetFloat@@YAMXZ" )
	BFME_TABLE_SLOT( table2Slot78, RefCountClass, "?invoke@Rva006CF5B0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot79, RefCountClass, "?m@Gen_006cf5c0@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot80, RefCountClass, "?parseNoLogOrCrash@@YAHQAPADH@Z" )
	BFME_TABLE_SLOT( table2Slot81, RefCountClass, "?Set_LOD_Bias@RenderObjClass@@UAEXM@Z" )
	BFME_TABLE_SLOT( table2Slot82, RefCountClass, "?Calculate_Cost_Value_Arrays@RenderObjClass@@UBEHMPAM0@Z" )
	BFME_TABLE_SLOT( table2Slot83, RefCountClass, "?Get_Current_LOD@RenderObjClass@@UAEPAV1@XZ" )
	BFME_TABLE_SLOT( table2Slot84, RefCountClass, "?m@Gen_006cf600@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot85, RefCountClass, "?Set_User_Data@RenderObjClass@@UAEXPAX_N@Z" )
	BFME_TABLE_SLOT( table2Slot86, RefCountClass, "?value@Rva006CF620Owner@@QBEHXZ" )
	BFME_TABLE_SLOT( table2Slot87, RefCountClass, "?value@Rva006CF630Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( table2Slot88, RefCountClass, "?Get_Snap_Point@RenderObjClass@@UAEXHPAVVector3@@@Z" )
	BFME_TABLE_SLOT( table2Slot89, RefCountClass, "?Get_Screen_Size@RenderObjClass@@UAEMAAVCameraClass@@@Z" )
	BFME_TABLE_SLOT( table2Slot90, RefCountClass, "?Control_Bone@RenderObjClass@@UAEXHABVMatrix3D@@_N@Z" )
	BFME_TABLE_SLOT( table2Slot91, RefCountClass, "?Scale@RenderObjClass@@UAEXM@Z" )
	BFME_TABLE_SLOT( table2Slot92, RefCountClass, "?Set_ObjectScale@RenderObjClass@@UAEXM@Z" )
	BFME_TABLE_SLOT( table2Slot93, RefCountClass, "?getBuildSubTask@DozerAIUpdate@@UAE?AW4DozerBuildSubTask@@XZ" )
	BFME_TABLE_SLOT( table2Slot94, RefCountClass, "?setBuildSubTask@DozerAIUpdate@@UAEXW4DozerBuildSubTask@@@Z" )
	BFME_TABLE_SLOT( table2Slot95, RefCountClass, "?Is_Really_Visible@RenderObjClass@@UAEHXZ" )
	BFME_TABLE_SLOT( table2Slot96, RefCountClass, "?Is_Not_Hidden_At_All@RenderObjClass@@UAEHXZ" )
	BFME_TABLE_SLOT( table2Slot97, RefCountClass, "?isVisible@RenderObjVisibleShim@@QBEHXZ" )
	BFME_TABLE_SLOT( table2Slot98, RefCountClass, "?Set_Visible@RenderObjClass@@UAEXHH@Z" )
	BFME_TABLE_SLOT( table2Slot99, RefCountClass, "?Is_Hidden@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( table2Slot100, RefCountClass, "?Set_Hidden@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot101, RefCountClass, "?Is_Animation_Hidden@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( table2Slot102, RefCountClass, "?Set_Animation_Hidden@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot103, RefCountClass, "?Is_Force_Visible@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( table2Slot104, RefCountClass, "?Set_Force_Visible@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot105, RefCountClass, "?Is_Translucent@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( table2Slot106, RefCountClass, "?Set_Translucent@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot107, RefCountClass, "?Is_Alpha@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( table2Slot108, RefCountClass, "?Set_Alpha@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot109, RefCountClass, "?Is_Additive@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( table2Slot110, RefCountClass, "?Set_Additive@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot111, RefCountClass, "?_bfme_ro_flag109@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( table2Slot112, RefCountClass, "?_bfme_ro_flag110@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot113, RefCountClass, "?_bfme_ro_flag111@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( table2Slot114, RefCountClass, "?_bfme_ro_flag112@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot115, RefCountClass, "?_bfme_ro_flag113@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( table2Slot116, RefCountClass, "?_bfme_ro_flag114@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot117, RefCountClass, "?_bfme_ro_flag115@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( table2Slot118, RefCountClass, "?_bfme_ro_flag116@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( table2Slot119, RefCountClass, "?Get_Collision_Type@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( table2Slot120, RefCountClass, "?Set_Collision_Type@RenderObjClass@@UAEXH_N@Z" )
	BFME_TABLE_SLOT( table2Slot121, RefCountClass, "?Is_Complete@RenderObjClass@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot122, RefCountClass, "?Is_In_Scene@RenderObjClass@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot123, RefCountClass, "?Get_Native_Screen_Size@RenderObjClass@@UBEMXZ" )
	BFME_TABLE_SLOT( table2Slot124, RefCountClass, "?Set_Native_Screen_Size@RenderObjClass@@UAEXM@Z" )
	BFME_TABLE_SLOT( table2Slot125, RefCountClass, "?Create_Decal@RenderObjClass@@UAEXPAVDecalGeneratorClass@@_N@Z" )
	BFME_TABLE_SLOT( table2Slot126, RefCountClass, "?Rva006CF9B0Pop4@@YGXPAX@Z" )
	BFME_TABLE_SLOT( table2Slot127, RefCountClass, "?invoke@Rva006CF9C0Owner@@QAEXHH@Z" )
	BFME_TABLE_SLOT( table2Slot128, RefCountClass, "?Update_Cached_Bounding_Volumes@RenderObjClass@@MBEXXZ" )
	BFME_TABLE_SLOT( table2Slot129, RefCountClass, "?Update_Sub_Object_Bits@RenderObjClass@@MAEXXZ" )
};

// Two members are reached only through their ILT thunks, whose targets carry
// no usable ledger identity yet:
//  * 0x0004ADD1 -> 0x0079EFD0 releases the index/vertex buffers, bump and
//    reflection textures -- Zero Hour's ReleaseResources, called at the same
//    point of the destructor (the ledger row there is still filed as a
//    non-virtual ??1WaterRenderObjClass);
//  * 0x00028B8C -> 0x007A1330 unlinks every node of the +0x2ac list and
//    deletes its element through the virtual destructor.
extern void j_0004add1();
extern void j_00028b8c();

class Rva007A5D10Call
{
};

static __forceinline void callThunk( WaterRenderObjClass *object, void ( *thunk )() )
{
	typedef void ( Rva007A5D10Call::*Function )();
	union { void ( *raw )(); Function member; } fn;
	fn.raw = thunk;
	( reinterpret_cast<Rva007A5D10Call *>( object )->*fn.member )();
}

static __forceinline void releaseResources( WaterRenderObjClass *water )
{
	callThunk( water, j_0004add1 );
}

static __forceinline void clearList2ac( WaterRenderObjClass *water )
{
	callThunk( water, j_00028b8c );
}

// ??1WaterRenderObjClass@@UAE@XZ
WaterRenderObjClass::~WaterRenderObjClass( void )
{
	W3DRadarResetLock();
	WaterDestructorGuard guard;

	REF_PTR_RELEASE( m_meshVertexMaterialClass );
	REF_PTR_RELEASE( m_vertexMaterialClass );
	REF_PTR_RELEASE( m_meshLight );
	REF_PTR_RELEASE( m_skyBox );

	if( m_meshData )
		delete [] m_meshData;
	m_meshData = 0;
	m_meshDataSize = 0;

	// Release strings allocated inside global water settings.
	int i;
	for( i = 0; i < WATER_SETTING_COUNT; i++ )
	{
		WaterSettings[ i ].m_skyTextureFile.clear();
		WaterSettings[ i ].m_waterTextureFile.clear();
	}
	( (WaterTransparencySetting *)TheWaterTransparency.getNonOverloadedPointer() )->deleteInstance();
	TheWaterTransparency = 0;
	releaseResources( this );

	for( SkyboxTextureSetMap::iterator it = TheSkyboxTextureSets.begin();
		it != TheSkyboxTextureSets.end(); ++it )
		delete it->second;

	if( m_waterTrackSystem )
		delete m_waterTrackSystem;

	clearList2ac( this );
}
