// ??0StreakLineClass@@QAE@XZ
// cl: /Igame/Libraries/Source/WWVegas/WWLib /DNDEBUG /MD /EHsc /Iinputs/reference/shims/sweep
// readable body of ??0StreakLineClass@@QAE@XZ: game/Libraries/Source/WWVegas/WW3D2/streak.cpp
//
// Retail 0x0091A730, 207 bytes. Named by the S4 ctor-then-publish caller as
// S4Made0091A730 (416-byte allocation). Identity is StreakLineClass: base
// RenderObjClass ctor at 0x009204B0, then SegLineRendererClass at +0x104 and
// StreakRendererClass at +0x154 -- the same offsets streak.cpp already uses.
//
// Retail EH map has null states 1 and 3 for Vector3/Vector4 array
// construction within the inlined vector constructors. Their real empty
// default constructors retain these states; treating either type as POD
// removes a state even though the zero-length vector emits no allocation.

// Array deallocation is nonthrowing; preserve the retail unwind lifetimes.
void operator delete[](void *) throw();

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Add@RenderObjClass@@UAEXPAVSceneClass@@@Z")() throw(...);
extern "C" void __identifier("?Add_Sub_Object_To_Bone@RenderObjClass@@UAEHPAV1@PBDPBVVector3@@@Z")() throw(...);
extern "C" void __identifier("?As_CubeTextureClass@TextureBaseClass@@UAEPAVCubeTextureClass@@XZ")() throw(...);
extern "C" void __identifier("?Calculate_Cost_Value_Arrays@RenderObjClass@@UBEHMPAM0@Z")() throw(...);
extern "C" void __identifier("?Cast_Ray@StreakLineClass@@UAE_NAAVRayCollisionTestClass@@@Z")() throw(...);
extern "C" void __identifier("?Control_Bone@RenderObjClass@@UAEXHABVMatrix3D@@_N@Z")() throw(...);
extern "C" void __identifier("?Create_Decal@RenderObjClass@@UAEXPAVDecalGeneratorClass@@_N@Z")() throw(...);
extern "C" void __identifier("?Decrement_LOD@RingRenderObjClass@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Get_Bone_Transform@RenderObjClass@@UAEABVMatrix3D@@H@Z")() throw(...);
extern "C" void __identifier("?Get_Bone_Transform@RenderObjClass@@UAEABVMatrix3D@@PBD@Z")() throw(...);
extern "C" void __identifier("?Get_Bounding_Box@RenderObjClass@@UBEABVAABoxClass@@XZ")() throw(...);
extern "C" void __identifier("?Get_Bounding_Sphere@RenderObjClass@@UBEABVSphereClass@@XZ")() throw(...);
extern "C" void __identifier("?Get_Collision_Type@RenderObjClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?Get_Cost@RingRenderObjClass@@UBEMXZ")() throw(...);
extern "C" void __identifier("?Get_Current_LOD@RenderObjClass@@UAEPAV1@XZ")() throw(...);
extern "C" void __identifier("?Get_Name@RenderObjClass@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Get_Native_Screen_Size@RenderObjClass@@UBEMXZ")() throw(...);
extern "C" void __identifier("?Get_Obj_Space_Bounding_Box@StreakLineClass@@UBEXAAVAABoxClass@@@Z")() throw(...);
extern "C" void __identifier("?Get_Obj_Space_Bounding_Sphere@HLodClass@@UBEXAAVSphereClass@@@Z")() throw(...);
extern "C" void __identifier("?Get_Post_Increment_Value@RingRenderObjClass@@UBEMXZ")() throw(...);
extern "C" void __identifier("?Get_Scene@RenderObjClass@@UAEPAVSceneClass@@XZ")() throw(...);
extern "C" void __identifier("?Get_Screen_Size@RenderObjClass@@UAEMAAVCameraClass@@@Z")() throw(...);
extern "C" void __identifier("?Get_Snap_Point@RenderObjClass@@UAEXHPAVVector3@@@Z")() throw(...);
extern "C" void __identifier("?Get_Sub_Object_By_Name@RenderObjClass@@UBEPAV1@PBDPAH@Z")() throw(...);
extern "C" void __identifier("?Get_Value@RingRenderObjClass@@UBEMXZ")() throw(...);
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
extern "C" void __identifier("?Prepare_LOD@RingRenderObjClass@@UAEXAAVCameraClass@@@Z")() throw(...);
extern "C" void __identifier("?Remove@RenderObjClass@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Remove_Sub_Objects_From_Bone@RenderObjClass@@UAEHH@Z")() throw(...);
extern "C" void __identifier("?Remove_Sub_Objects_From_Bone@RenderObjClass@@UAEHPBD@Z")() throw(...);
extern "C" void __identifier("?Render@StreakLineClass@@UAEXAAVRenderInfoClass@@@Z")() throw(...);
extern "C" void __identifier("?Rva006CF340Zero@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva006CF430Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva006CF530@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva006CF560@@YAXXZ")() throw(...);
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
extern "C" void __identifier("?Set_Sort_Level@RenderObjClass@@UAEXH@Z")() throw(...);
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
extern "C" void __identifier("?advanceMax@Rva00919940@@QAEXXZ")() throw(...);
extern "C" void __identifier("?b_006cf350@@YAXXZ")() throw(...);
extern "C" void __identifier("?d_006cf4f0@@YGXPAX00@Z")() throw(...);
extern "C" void __identifier("?get@Rva00918330DwordField@@QBEHXZ")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?getBaseModelName@Rva006CF310RenderObjClass@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?getCount@MultiIniFieldParse@@QBEHXZ")() throw(...);
extern "C" void __identifier("?getPlayerColor@Player@@QBEHXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF300Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF320Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF450Owner@@QAEXHHHHH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF460Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF4C0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF4D0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF510Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva006CF9C0Owner@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?isCurrentlyPlaying@AudioManager@@UAE_NI@Z")() throw(...);
extern "C" void __identifier("?isVisible@RenderObjVisibleShim@@QBEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_006cf3f0@@QAEHH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_006cf480@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_006cf490@@QAEHH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_006cf520@@QAE_NH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_006cf600@@QAEHXZ")() throw(...);
extern "C" void __identifier("?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z")() throw(...);
extern "C" void __identifier("?scale@Rva00918FF0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?set@Rva00919A30@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?value@Rva006CF2D0Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva006CF2E0Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva006CF390Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva006CF470Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva006CF500Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva006CF620Owner@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva006CF630Owner@@QAEHXZ")() throw(...);

class RefCountClass
{
public:
	RefCountClass();
	virtual void Delete_This();
	virtual ~RefCountClass();
	int NumRefs;
	BFME_TABLE_BASE
};

class MultiListObjectClass
{
public:
	MultiListObjectClass();
	virtual ~MultiListObjectClass();
	void *ListNode;
};

// upstream layout: inputs/reference/shims/sweep/rendobj.h (BFME RenderObjClass is 0xC8)
class RenderObjClass : public RefCountClass, public MultiListObjectClass
{
public:
	RenderObjClass();
	virtual int Class_ID() const;
	virtual ~RenderObjClass();

protected:
	char m_tail[0xB8];
};

#include "simplevec.h"

#include "../WWMath/vector3.h"

#include "../WWMath/vector4.h"

// upstream layout: game/Libraries/Source/WWVegas/WW3D2/seglinerenderer.h
class SegLineRendererClass
{
public:
	SegLineRendererClass();
	SegLineRendererClass(const SegLineRendererClass &);
	~SegLineRendererClass();

private:
	char m_storage[0x50];
};

// upstream layout: game/Libraries/Source/WWVegas/WW3D2/StreakRendererCtor.cpp
class StreakRendererClass
{
public:
	StreakRendererClass();
	StreakRendererClass(const StreakRendererClass &);
	~StreakRendererClass();

private:
	char m_storage[0x4C];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/streak.h
// offsets: StreakLineClass_Get_Obj_Space_Bounding_Box.cpp
class StreakLineClass : public RenderObjClass
{
public:
	StreakLineClass();
	StreakLineClass(const StreakLineClass &);
	virtual RenderObjClass *Clone() const;

private:
	unsigned int MaxSubdivisionLevels;
	unsigned int *Personalities;
	float NormalizedScreenArea;
	SimpleDynVecClass<Vector3> PointLocations;
	SimpleDynVecClass<Vector4> PointColors;
	SimpleDynVecClass<float> PointWidths;
	SegLineRendererClass LineRenderer;
	StreakRendererClass StreakRenderer;
public:
	BFME_TABLE_SLOT( tableSlot04, RefCountClass, "?value@Rva006CF2E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot05, RefCountClass, "?value@Rva006CF2D0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot06, RefCountClass, "?Get_Name@RenderObjClass@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot07, RefCountClass, "?invoke@Rva006CF300Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot08, RefCountClass, "?getBaseModelName@Rva006CF310RenderObjClass@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot09, RefCountClass, "?invoke@Rva006CF320Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot10, RefCountClass, "?scale@Rva00918FF0@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, RefCountClass, "?Rva006CF340Zero@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, RefCountClass, "?Render@StreakLineClass@@UAEXAAVRenderInfoClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot13, RefCountClass, "?Rva00725FB0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot14, RefCountClass, "?b_006cf350@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, RefCountClass, "?Add@RenderObjClass@@UAEXPAVSceneClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot16, RefCountClass, "?Remove@RenderObjClass@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot17, RefCountClass, "?Get_Scene@RenderObjClass@@UAEPAVSceneClass@@XZ" )
	BFME_TABLE_SLOT( tableSlot18, RefCountClass, "?getCount@MultiIniFieldParse@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot19, RefCountClass, "?Set_Container@RenderObjClass@@UAEXPAV1@@Z" )
	BFME_TABLE_SLOT( tableSlot20, RefCountClass, "?Validate_Transform@RenderObjClass@@UBEXXZ" )
	BFME_TABLE_SLOT( tableSlot21, RefCountClass, "?Set_Transform@RenderObjClass@@UAEXABVMatrix3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot22, RefCountClass, "?Set_Position@RenderObjClass@@UAEXABVVector3@@@Z" )
	BFME_TABLE_SLOT( tableSlot23, RefCountClass, "?_bfme_ro_set_98@RenderObjClass@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot24, RefCountClass, "?_bfme_ro_get_98@RenderObjClass@@UBEMXZ" )
	BFME_TABLE_SLOT( tableSlot25, RefCountClass, "?Notify_Added@RenderObjClass@@UAEXPAVSceneClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot26, RefCountClass, "?Notify_Removed@RenderObjClass@@UAEXPAVSceneClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot27, RefCountClass, "?value@Rva006CF390Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot28, RefCountClass, "?_bfme_ro_v28@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( tableSlot29, RefCountClass, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot30, RefCountClass, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot31, RefCountClass, "?Get_Sub_Object_By_Name@RenderObjClass@@UBEPAV1@PBDPAH@Z" )
	BFME_TABLE_SLOT( tableSlot32, RefCountClass, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot33, RefCountClass, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot34, RefCountClass, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot35, RefCountClass, "?m@Gen_006cf3f0@@QAEHH@Z" )
	BFME_TABLE_SLOT( tableSlot36, RefCountClass, "?Add_Sub_Object_To_Bone@RenderObjClass@@UAEHPAV1@PBDPBVVector3@@@Z" )
	BFME_TABLE_SLOT( tableSlot37, RefCountClass, "?IgnoreThreeArgumentsReturnZeroAlternateThunk@@YGHHHH@Z" )
	BFME_TABLE_SLOT( tableSlot38, RefCountClass, "?Remove_Sub_Objects_From_Bone@RenderObjClass@@UAEHPBD@Z" )
	BFME_TABLE_SLOT( tableSlot39, RefCountClass, "?Remove_Sub_Objects_From_Bone@RenderObjClass@@UAEHH@Z" )
	BFME_TABLE_SLOT( tableSlot40, RefCountClass, "?_bfme_ro_v40@RenderObjClass@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot41, RefCountClass, "?Update_Sub_Object_Transforms@RenderObjClass@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot42, RefCountClass, "?invoke@Rva006CF460Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot43, RefCountClass, "?invoke@Rva006CF450Owner@@QAEXHHHHH@Z" )
	BFME_TABLE_SLOT( tableSlot44, RefCountClass, "?Set_Animation@RenderObjClass@@UAEXPAVHAnimClass@@MH@Z" )
	BFME_TABLE_SLOT( tableSlot45, RefCountClass, "?Rva006CF430Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot46, RefCountClass, "?value@Rva006CF470Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot47, RefCountClass, "?m@Gen_006cf480@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot48, RefCountClass, "?m@Gen_006cf490@@QAEHH@Z" )
	BFME_TABLE_SLOT( tableSlot49, RefCountClass, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot50, RefCountClass, "?Get_Bone_Transform@RenderObjClass@@UAEABVMatrix3D@@H@Z" )
	BFME_TABLE_SLOT( tableSlot51, RefCountClass, "?Get_Bone_Transform@RenderObjClass@@UAEABVMatrix3D@@PBD@Z" )
	BFME_TABLE_SLOT( tableSlot52, RefCountClass, "?isCurrentlyPlaying@AudioManager@@UAE_NI@Z" )
	BFME_TABLE_SLOT( tableSlot53, RefCountClass, "?invoke@Rva006CF4C0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot54, RefCountClass, "?invoke@Rva006CF4D0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot55, RefCountClass, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot56, RefCountClass, "?d_006cf4f0@@YGXPAX00@Z" )
	BFME_TABLE_SLOT( tableSlot57, RefCountClass, "?value@Rva006CF500Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot58, RefCountClass, "?invoke@Rva006CF510Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot59, RefCountClass, "?Cast_Ray@StreakLineClass@@UAE_NAAVRayCollisionTestClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot60, RefCountClass, "?m@Gen_006cf520@@QAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot61, RefCountClass, "?Intersect@RenderObjClass@@UAE_NPAVIntersectionClass@@PAVIntersectionResultClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot62, RefCountClass, "?Intersect_Sphere@RenderObjClass@@UAE_NPAVIntersectionClass@@PAVIntersectionResultClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot63, RefCountClass, "?Intersect_Sphere_Quick@RenderObjClass@@UAE_NPAVIntersectionClass@@PAVIntersectionResultClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot64, RefCountClass, "?Get_Bounding_Sphere@RenderObjClass@@UBEABVSphereClass@@XZ" )
	BFME_TABLE_SLOT( tableSlot65, RefCountClass, "?Get_Bounding_Box@RenderObjClass@@UBEABVAABoxClass@@XZ" )
	BFME_TABLE_SLOT( tableSlot66, RefCountClass, "?Get_Obj_Space_Bounding_Sphere@HLodClass@@UBEXAAVSphereClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot67, RefCountClass, "?Get_Obj_Space_Bounding_Box@StreakLineClass@@UBEXAAVAABoxClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot68, RefCountClass, "?Rva006CF530@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot69, RefCountClass, "?_bfme_ro_set_8c@RenderObjClass@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot70, RefCountClass, "?_bfme_ro_get_8c@RenderObjClass@@UBEMXZ" )
	BFME_TABLE_SLOT( tableSlot71, RefCountClass, "?Prepare_LOD@RingRenderObjClass@@UAEXAAVCameraClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot72, RefCountClass, "?Rva006CF560@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot73, RefCountClass, "?advanceMax@Rva00919940@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot74, RefCountClass, "?Decrement_LOD@RingRenderObjClass@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot75, RefCountClass, "?Get_Cost@RingRenderObjClass@@UBEMXZ" )
	BFME_TABLE_SLOT( tableSlot76, RefCountClass, "?Get_Value@RingRenderObjClass@@UBEMXZ" )
	BFME_TABLE_SLOT( tableSlot77, RefCountClass, "?Get_Post_Increment_Value@RingRenderObjClass@@UBEMXZ" )
	BFME_TABLE_SLOT( tableSlot78, RefCountClass, "?set@Rva00919A30@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot79, RefCountClass, "?getPlayerColor@Player@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot80, RefCountClass, "?get@Rva00918330DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot81, RefCountClass, "?Set_LOD_Bias@RenderObjClass@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot82, RefCountClass, "?Calculate_Cost_Value_Arrays@RenderObjClass@@UBEHMPAM0@Z" )
	BFME_TABLE_SLOT( tableSlot83, RefCountClass, "?Get_Current_LOD@RenderObjClass@@UAEPAV1@XZ" )
	BFME_TABLE_SLOT( tableSlot84, RefCountClass, "?m@Gen_006cf600@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot85, RefCountClass, "?Set_User_Data@RenderObjClass@@UAEXPAX_N@Z" )
	BFME_TABLE_SLOT( tableSlot86, RefCountClass, "?value@Rva006CF620Owner@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot87, RefCountClass, "?value@Rva006CF630Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot88, RefCountClass, "?Get_Snap_Point@RenderObjClass@@UAEXHPAVVector3@@@Z" )
	BFME_TABLE_SLOT( tableSlot89, RefCountClass, "?Get_Screen_Size@RenderObjClass@@UAEMAAVCameraClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot90, RefCountClass, "?Control_Bone@RenderObjClass@@UAEXHABVMatrix3D@@_N@Z" )
	BFME_TABLE_SLOT( tableSlot91, RefCountClass, "?Scale@RenderObjClass@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot92, RefCountClass, "?Set_ObjectScale@RenderObjClass@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot93, RefCountClass, "?As_CubeTextureClass@TextureBaseClass@@UAEPAVCubeTextureClass@@XZ" )
	BFME_TABLE_SLOT( tableSlot94, RefCountClass, "?Set_Sort_Level@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot95, RefCountClass, "?Is_Really_Visible@RenderObjClass@@UAEHXZ" )
	BFME_TABLE_SLOT( tableSlot96, RefCountClass, "?Is_Not_Hidden_At_All@RenderObjClass@@UAEHXZ" )
	BFME_TABLE_SLOT( tableSlot97, RefCountClass, "?isVisible@RenderObjVisibleShim@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot98, RefCountClass, "?Set_Visible@RenderObjClass@@UAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot99, RefCountClass, "?Is_Hidden@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( tableSlot100, RefCountClass, "?Set_Hidden@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot101, RefCountClass, "?Is_Animation_Hidden@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( tableSlot102, RefCountClass, "?Set_Animation_Hidden@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot103, RefCountClass, "?Is_Force_Visible@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( tableSlot104, RefCountClass, "?Set_Force_Visible@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot105, RefCountClass, "?Is_Translucent@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( tableSlot106, RefCountClass, "?Set_Translucent@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot107, RefCountClass, "?Is_Alpha@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( tableSlot108, RefCountClass, "?Set_Alpha@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot109, RefCountClass, "?Is_Additive@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( tableSlot110, RefCountClass, "?Set_Additive@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot111, RefCountClass, "?_bfme_ro_flag109@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( tableSlot112, RefCountClass, "?_bfme_ro_flag110@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot113, RefCountClass, "?_bfme_ro_flag111@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( tableSlot114, RefCountClass, "?_bfme_ro_flag112@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot115, RefCountClass, "?_bfme_ro_flag113@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( tableSlot116, RefCountClass, "?_bfme_ro_flag114@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot117, RefCountClass, "?_bfme_ro_flag115@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( tableSlot118, RefCountClass, "?_bfme_ro_flag116@RenderObjClass@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot119, RefCountClass, "?Get_Collision_Type@RenderObjClass@@UBEHXZ" )
	BFME_TABLE_SLOT( tableSlot120, RefCountClass, "?Set_Collision_Type@RenderObjClass@@UAEXH_N@Z" )
	BFME_TABLE_SLOT( tableSlot121, RefCountClass, "?Is_Complete@RenderObjClass@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot122, RefCountClass, "?Is_In_Scene@RenderObjClass@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot123, RefCountClass, "?Get_Native_Screen_Size@RenderObjClass@@UBEMXZ" )
	BFME_TABLE_SLOT( tableSlot124, RefCountClass, "?Set_Native_Screen_Size@RenderObjClass@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot125, RefCountClass, "?Create_Decal@RenderObjClass@@UAEXPAVDecalGeneratorClass@@_N@Z" )
	BFME_TABLE_SLOT( tableSlot126, RefCountClass, "?Rva006CF9B0Pop4@@YGXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot127, RefCountClass, "?invoke@Rva006CF9C0Owner@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot128, RefCountClass, "?Update_Cached_Bounding_Volumes@RenderObjClass@@MBEXXZ" )
	BFME_TABLE_SLOT( tableSlot129, RefCountClass, "?Update_Sub_Object_Bits@RenderObjClass@@MAEXXZ" )
};

// ??0StreakLineClass@@QAE@XZ
StreakLineClass::StreakLineClass(void) :
	MaxSubdivisionLevels(0),
	NormalizedScreenArea(0.0f),
	PointLocations(0),
	PointColors(0),
	PointWidths(0),
	LineRenderer(),
	StreakRenderer()
{
	Personalities = 0;
}

// The retail copy constructor deliberately default-constructs RenderObjClass.
StreakLineClass::StreakLineClass(const StreakLineClass &src) :
 MaxSubdivisionLevels(src.MaxSubdivisionLevels),
 Personalities(src.Personalities),
 NormalizedScreenArea(src.NormalizedScreenArea),
 PointLocations(src.PointLocations),
 PointColors(src.PointColors),
 PointWidths(src.PointWidths),
 LineRenderer(src.LineRenderer),
 StreakRenderer(src.StreakRenderer)
{}
