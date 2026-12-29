// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/Wwutil /Igame/Libraries/Source/WWVegas/WWDownload /Igame/Libraries/Source/Compression /Igame/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/shims/sweep
// Retail RVA 0x009566D0, complete 143-byte constructor.
// W3DStreakDraw constructs this segmented-line-family RenderObj child.
// Complete primary/secondary tables contain 130/1 entries; all 17 child
// overrides and the four-state constructor cleanup are independently audited.
// The matched W3DStreakDraw caller and its configuration methods identify the
// constructed object as BfmeStreakObject.
// This TU uses the complete reconciled RenderObj interface and declares the
// 17 raw target replacements (including its compiler-generated deleting dtor).
#include "vector3.h"
#include "rendobj.h"
#include "simplevec.h"

// The terminal member is a proven nontrivial 0x24-byte value: its first field
// is a TextureRef whose retail destructor is out of line at RVA 0x00975010.
class TextureRef
{
public:
    TextureRef() : m_ptr(0) {}
    ~TextureRef();
private:
    void *m_ptr;
};

class Rva00974F80
{
public:
    Rva00974F80();
private:
    TextureRef m_tex;
    char m_storage[0x20];
};

// Puts a matched body into a table slot whose signature comes from a header.
// The table address decides the target; SYMBOL is the name the ledger gives it.
#define STREAK_SLOT( RET, METHOD, PARAMS, QUAL, ARGS, SYMBOL ) \
	virtual RET METHOD PARAMS QUAL \
	{ \
		struct __single_inheritance Body {}; \
		union { void (*symbol)(); RET (Body::*member) PARAMS; } call; \
		call.symbol = &__identifier( SYMBOL ); \
		return ((Body *)this->*call.member) ARGS; \
	}

extern "C" void __identifier("?Clone@Bitmap2DObjClass@@UBEPAVRenderObjClass@@XZ")() throw(...);
extern "C" void __identifier("?Class_ID@SegmentedLineClass@@UBEHXZ")() throw(...);
extern "C" void __identifier("?Get_Cost@SegmentedLineClass@@UBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva00955C30@@QBEHXZ")() throw(...);
extern "C" void __identifier("?Render@Bitmap2DObjClass@@UAEXAAVRenderInfoClass@@@Z")() throw(...);
extern "C" void __identifier("?Get_Obj_Space_Bounding_Sphere@Rva00956670@@UBEXAAVSphereClass@@@Z")() throw(...);
extern "C" void __identifier("?body@Rva00955890Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?Rva009558A0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva009558B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?rva009558D0@BfmeStreakObject@@QBEMXZ")() throw(...);
extern "C" void __identifier("?Rva009558E0GetFloat@@YAMXZ")() throw(...);
extern "C" void __identifier("?body@Rva009558F0Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00955900Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00955910Zero@@QBEHXZ")() throw(...);

class BfmeStreakObject : public RenderObjClass
{
public:
    BfmeStreakObject();

    // Target primary slots 1, 2, 3, 10, 12, 59, 66, 67, 71, 73-80.
    // Signatures are taken directly from the reconciled RenderObjClass header.
    STREAK_SLOT( RenderObjClass *, Clone, (void), const, (), "?Clone@Bitmap2DObjClass@@UBEPAVRenderObjClass@@XZ" )
    STREAK_SLOT( int, Class_ID, (void), const, (), "?Class_ID@SegmentedLineClass@@UBEHXZ" )
    STREAK_SLOT( int, Get_Num_Polys, (void), const, (), "?get@Rva00955C30@@QBEHXZ" )
    STREAK_SLOT( void, Render, (RenderInfoClass &rinfo), , ( rinfo ), "?Render@Bitmap2DObjClass@@UAEXAAVRenderInfoClass@@@Z" )
    virtual bool Cast_Ray(RayCollisionTestClass &raytest);
    STREAK_SLOT( void, Get_Obj_Space_Bounding_Sphere, (SphereClass &sphere), const, ( sphere ), "?Get_Obj_Space_Bounding_Sphere@Rva00956670@@UBEXAAVSphereClass@@@Z" )
    virtual void Get_Obj_Space_Bounding_Box(AABoxClass &box) const;
    STREAK_SLOT( void, Prepare_LOD, (CameraClass &camera), , ( camera ), "?body@Rva00955890Body@@QAEXH@Z" )
    STREAK_SLOT( void, Increment_LOD, (void), , (), "?Rva009558A0Noop@@YAXXZ" )
    STREAK_SLOT( void, Decrement_LOD, (void), , (), "?Rva009558B0Noop@@YAXXZ" )
    STREAK_SLOT( float, Get_Cost, (void), const, (), "?Get_Cost@SegmentedLineClass@@UBEMXZ" )
    STREAK_SLOT( float, Get_Value, (void), const, (), "?rva009558D0@BfmeStreakObject@@QBEMXZ" )
    STREAK_SLOT( float, Get_Post_Increment_Value, (void), const, (), "?Rva009558E0GetFloat@@YAMXZ" )
    STREAK_SLOT( void, Set_LOD_Level, (int lod), , ( lod ), "?body@Rva009558F0Body@@QAEXH@Z" )
    STREAK_SLOT( int, Get_LOD_Level, (void), const, (), "?value@Rva00955900Zero@@QBEHXZ" )
    STREAK_SLOT( int, Get_LOD_Count, (void), const, (), "?value@Rva00955910Zero@@QBEHXZ" )

private:
    SimpleDynVecClass<Vector3> m_points;
    SimpleDynVecClass<float> m_widths;
    Rva00974F80 m_renderer;
};

// ??0BfmeStreakObject@@QAE@XZ
BfmeStreakObject::BfmeStreakObject()
    : m_points(0),
      m_widths(0),
      m_renderer()
{}
