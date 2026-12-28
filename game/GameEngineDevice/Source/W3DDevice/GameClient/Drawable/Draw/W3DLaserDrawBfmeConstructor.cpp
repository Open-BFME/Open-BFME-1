// Factory 0x006BF150 calls new W3DLaserDraw. The module table pairs that factory with the name W3DLaserDraw.
// BFME changes the field offsets from the reference class in W3DLaserDraw.cpp, so this constructor defines its layout here.
// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas /Igame/Libraries/Source/WWVegas/WWDebug
// stlport

// Retail compiles STLport without its try/catch wrappers.
#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>

#include "../../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00113990Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00113B50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva007500B0@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva00750170GetFloat@@YAMXZ")() throw(...);
extern "C" void __identifier("?Rva007501B0Ret4@@YGXH@Z")() throw(...);
extern "C" void __identifier("?Rva007501C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?allocateShadows@W3DLaserDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?b_00113b70@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeCondition4Callback@DrawModule@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00756C80@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?body@Rva00757B70Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?body@Rva00757B80Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?body@Rva00757B90Body@@QAEXHHH@Z")() throw(...);
extern "C" void __identifier("?callTwo@Rva00750010@@QAEXPAX0@Z")() throw(...);
extern "C" void __identifier("?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getLaserDrawInterface@W3DLaserDraw@@UAEPAVLaserDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getLaserDrawInterface@W3DLaserDraw@@UBEPBVLaserDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@W3DLaserDraw@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00113E70Caller@@QAEXPAVRva00113E70Target@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113b40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0074ffa0@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?name@Rva00113E50Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?name@Rva00757B40Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?noop@Rva0074FFD0Object@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?noop@Rva00750080Owner@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?reactToGeometryChange@W3DLaserDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?releaseShadows@W3DLaserDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@Rva00756CF0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00113B60@W3DLightDraw@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva0074FF80@DrawModule@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva0074FFB0@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva0074FFC0@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva0074FFE0@DrawModule@@UAEXM@Z")() throw(...);
extern "C" void __identifier("?rva0074FFF0@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750000@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750020@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750030@DrawModule@@UAEXII@Z")() throw(...);
extern "C" void __identifier("?rva00750040@DrawModule@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00750050@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750060@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750070@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750090@DrawModule@@UAEXIII@Z")() throw(...);
extern "C" void __identifier("?rva007500A0@DrawModule@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva007500C0@DrawModule@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?rva00750160@DrawModule@@UAEPAXXZ")() throw(...);
extern "C" void __identifier("?rva00750180@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750190@DrawModule@@UAEXII@Z")() throw(...);
extern "C" void __identifier("?rva007501A0@DrawModule@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?rva007501D0@DrawModule@@QAEXII@Z")() throw(...);
extern "C" void __identifier("?rva007501E0@DrawModule@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva007501F0@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750200@DrawModule@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva00750210@DrawModule@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?setHidden@DrawModule@@UAEX_N@Z")() throw(...);
extern "C" void __identifier("?value@Rva00757BB0ByteConstant@@QBEEXZ")() throw(...);

template<class T> inline T rotation_sweep_copy_(T value) { return value; }

#define TRUE 1

#include "../../../../../../GameEngine/Include/Common/ScalarTypes.h"




typedef int Color;

extern "C" const char __identifier("?g_bfmeEmptyAscii@@3QBDB")[];
#define Rva006A16B0Empty __identifier("?g_bfmeEmptyAscii@@3QBDB")

// The AsciiString helper copies one pointer and increments the word at +4.
// This BFME view matches TextureClass's pointer and reference-count layout.
class AsciiString
{
public:
	Char *str(void) const
	{
		Char *s = m_data;
		if (s != NULL)
			s += 8;
		else
			s = (Char *)Rva006A16B0Empty;
		return s;
	}

	AsciiString(const AsciiString &other) : m_data(other.m_data)
	{
		if (m_data)
			++*(unsigned short *)(m_data + 4);
	}

private:
	Char *m_data;
};

class TextureClass
{
public:
	void Add_Ref(void) { ++m_refCount; }
	void Release_Ref(void);

private:
	Int m_pad00;
	unsigned short m_refCount;
};




#include "WW3D2/surfaceclass.h"

class W3DRadarResetSurface
{
public:
	~W3DRadarResetSurface();
	void Get_Description(SurfaceClass::SurfaceDescription &desc)
	{
		((SurfaceClass *)this)->Get_Description(desc);
	}

private:
	void *m_surface;
};

class W3DRadarResetTexture
{
public:
	TextureClass *m_texture;

	W3DRadarResetTexture(const W3DRadarResetTexture &other) :
		m_texture(other.m_texture)
	{
		if (m_texture)
			m_texture->Add_Ref();
	}

	W3DRadarResetTexture &operator=(const W3DRadarResetTexture &other)
	{
		m_texture = other.m_texture;
		if (m_texture)
			m_texture->Add_Ref();
		return *this;
	}

	~W3DRadarResetTexture(void)
	{
		if (m_texture)
			m_texture->Release_Ref();
	}

	W3DRadarResetSurface getSurfaceLevel(void);
};

class BFMEWaterTrackTextureHandle : public W3DRadarResetTexture
{
};

extern BFMEWaterTrackTextureHandle BFMEGetWaterTrackTexture(
	Char *name, Int mipCount, Int format);

class Thing;
class Matrix3D;
class ModuleData
{
	char m_pad00[8];
};

class BfmeLaserDrawParams
{
public:
	BfmeLaserDrawParams(void)
	{
		m_f10 = 1; m_f14 = 1; m_f18 = 1;
		m_i1c = -1; m_i20 = -1;
		m_f00 = 1.0f; m_f04 = 1.0f; m_f08 = 1.0f;
		m_f0c = 0; m_i24 = 0;
	}

	Real m_f00;
	Real m_f04;
	Real m_f08;
	Real m_f0c;
	Int m_f10;
	Int m_f14;
	Int m_f18;
	Int m_i1c;
	Int m_i20;
	Int m_i24;
};

class W3DLaserDrawModuleData : public ModuleData
{
public:
	Color m_innerColor;
	Color m_outerColor;
	Real m_innerBeamWidth;
	Real m_outerBeamWidth;
	Real m_scrollRate;
	Bool m_tile;
	char m_pad1d[3];
	UnsignedInt m_numBeams;
	UnsignedInt m_maxIntensityFrames;
	UnsignedInt m_fadeFrames;
	std::vector<AsciiString> m_textureNames;
	UnsignedInt m_segments;
	Real m_arcHeight;
	Real m_segmentOverlapRatio;
	Real m_tilingScalar;
	Int m_field48;
	Int valueAtUnmodelled0048() const { return m_field48; }
	BfmeLaserDrawParams m_params;
};

class DrawableModule
{
public:
	virtual ~DrawableModule();

protected:
	W3DLaserDrawModuleData *m_moduleData;
	Int m_bfmeField;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, DrawableModule, "?Rva00113990Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, DrawableModule, "?name@Rva00113E50Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, DrawableModule, "?invoke@Rva00113E70Caller@@QAEXPAVRva00113E70Target@@@Z" )
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, DrawableModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, DrawableModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot07, DrawableModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, DrawableModule, "?b_00113b70@@YAXXZ" )
};

class DrawModule : public DrawableModule
{
public:
	DrawModule(Thing *thing, const ModuleData *moduleData);
	virtual void doDrawModule(const Matrix3D *transform) = 0;
};

// Address 0x011229A0 is one table with one recorded identity: ??_7Rva00756C70@@6B@
// (TinyVfptrCtors.cpp holds its constructor). This view's private table spelled it
// ??_7LaserDrawInterface@@6B@, so the base subobject's vptr store names the record.
extern "C" void *__identifier("??_7Rva00756C70@@6B@")[];

class __declspec(novtable) LaserDrawInterface
{
public:
	LaserDrawInterface(void)
	{
		*(volatile void **)this = (void *)__identifier("??_7Rva00756C70@@6B@");
	}

	virtual void bfmeLaserDrawInterfaceSlot(void);
};

class ShaderClass
{
public:
	static ShaderClass _PresetAdditiveShader;
	Int m_bits;

	ShaderClass(const ShaderClass &other) { m_bits = other.m_bits; }
};


// Retail thunk 0x0094F960 adjusts ECX by 0xE0 then jumps to Set_Texture.
// This view passes the TextureClass pointer by reference.
class Rva0094F960
{
public:
	void apply(TextureClass *const &texture);
};

class SegLineRendererClass
{
public:
	enum TextureMapMode
	{
		TILED_TEXTURE_MAP = 2
	};

};

class Vector3
{
public:
	Vector3(Real x, Real y, Real z) : X(x), Y(y), Z(z) { }

	Real X;
	Real Y;
	Real Z;
};

class Vector2
{
public:
	Vector2(Real x, Real y) : X(x), Y(y) { }

	Real X;
	Real Y;
};

class SegmentedLineClass
{
public:
	SegmentedLineClass(void);

	char m_pad04[0x12c];

	virtual void bfmeVpad000();
	virtual void bfmeVpad001();
	virtual void bfmeVpad002();
	virtual void bfmeVpad003();
	virtual void bfmeVpad004();
	virtual void bfmeVpad005();
	virtual void bfmeVpad006();
	virtual void bfmeVpad007();
	virtual void bfmeVpad008();
	virtual void bfmeVpad009();
	virtual void bfmeVpad010();
	virtual void bfmeVpad011();
	virtual void bfmeVpad012();
	virtual void bfmeVpad013();
	virtual void bfmeVpad014();
	virtual void bfmeVpad015();
	virtual void bfmeVpad016();
	virtual void bfmeVpad017();
	virtual void bfmeVpad018();
	virtual void bfmeVpad019();
	virtual void bfmeVpad020();
	virtual void bfmeVpad021();
	virtual void bfmeVpad022();
	virtual void bfmeVpad023();
	virtual void bfmeVpad024();
	virtual void bfmeVpad025();
	virtual void bfmeVpad026();
	virtual void bfmeVpad027();
	virtual void bfmeVpad028();
	virtual void bfmeVpad029();
	virtual void bfmeVpad030();
	virtual void bfmeVpad031();
	virtual void bfmeVpad032();
	virtual void bfmeVpad033();
	virtual void bfmeVpad034();
	virtual void bfmeVpad035();
	virtual void bfmeVpad036();
	virtual void bfmeVpad037();
	virtual void bfmeVpad038();
	virtual void bfmeVpad039();
	virtual void bfmeVpad040();
	virtual void bfmeVpad041();
	virtual void bfmeVpad042();
	virtual void bfmeVpad043();
	virtual void bfmeVpad044();
	virtual void bfmeVpad045();
	virtual void bfmeVpad046();
	virtual void bfmeVpad047();
	virtual void bfmeVpad048();
	virtual void bfmeVpad049();
	virtual void bfmeVpad050();
	virtual void bfmeVpad051();
	virtual void bfmeVpad052();
	virtual void bfmeVpad053();
	virtual void bfmeVpad054();
	virtual void bfmeVpad055();
	virtual void bfmeVpad056();
	virtual void bfmeVpad057();
	virtual void bfmeVpad058();
	virtual void bfmeVpad059();
	virtual void bfmeVpad060();
	virtual void bfmeVpad061();
	virtual void bfmeVpad062();
	virtual void bfmeVpad063();
	virtual void bfmeVpad064();
	virtual void bfmeVpad065();
	virtual void bfmeVpad066();
	virtual void bfmeVpad067();
	virtual void bfmeVpad068();
	virtual void bfmeVpad069();
	virtual void bfmeVpad070();
	virtual void bfmeVpad071();
	virtual void bfmeVpad072();
	virtual void bfmeVpad073();
	virtual void bfmeVpad074();
	virtual void bfmeVpad075();
	virtual void bfmeVpad076();
	virtual void bfmeVpad077();
	virtual void bfmeVpad078();
	virtual void bfmeVpad079();
	virtual void bfmeVpad080();
	virtual void bfmeVpad081();
	virtual void bfmeVpad082();
	virtual void bfmeVpad083();
	virtual void bfmeVpad084();
	virtual void bfmeVpad085();
	virtual void bfmeVpad086();
	virtual void bfmeVpad087();
	virtual void bfmeVpad088();
	virtual void bfmeVpad089();
	virtual void bfmeVpad090();
	virtual void bfmeVpad091();
	virtual void bfmeVpad092();
	virtual void bfmeVpad093();
	virtual void bfmeVpad094();
	virtual void bfmeVpad095();
	virtual void bfmeVpad096();
	virtual void bfmeVpad097();
	virtual void bfmeVpad098();
	virtual void bfmeVpad099();
	virtual void bfmeVpad100();
	virtual void bfmeVpad101();
	virtual void bfmeVpad102();
	virtual void bfmeVpad103();
	virtual void Set_Visible(Int visible);

	void Set_Shader(ShaderClass shader);
	void Set_Width(Real width);
	void Set_Color(const Vector3 &color);
	void Set_UV_Offset_Rate(const Vector2 &rate);
	void Set_Texture_Mapping_Mode(SegLineRendererClass::TextureMapMode mode);
};

class RTS3DScene
{
public:
	virtual void bfmeSceneSlot0(void);
	virtual void bfmeSceneSlot1(void);
	virtual void Add_Render_Object(SegmentedLineClass *line);
};

class W3DDisplay
{
public:
	static RTS3DScene *m_3DScene;
};


class W3DLaserDraw : public DrawModule, public LaserDrawInterface
{
public:
	W3DLaserDraw(Thing *thing, const ModuleData *moduleData);
	virtual void doDrawModule(const Matrix3D *transform);

protected:
	virtual ~W3DLaserDraw(void);
	SegmentedLineClass **m_line3D;
	std::vector<BFMEWaterTrackTextureHandle> m_textureVector;
	Real m_textureAspectRatio;
	Bool m_selfDirty;
	char m_pad25[3];
	Int m_field28;
	Real m_field2c;
	Int m_field30;
	BfmeLaserDrawParams m_params;
public:
	BFME_TABLE_SLOT( tableSlot01, DrawableModule, "?reset@Rva00756CF0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, DrawableModule, "?name@Rva00757B40Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, DrawableModule, "?bfmeSeed@Gen_00756C80@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( tableSlot04, DrawableModule, "?getModuleNameKey@W3DLaserDraw@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( tableSlot10, DrawableModule, "?body@Rva00757B70Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot11, DrawableModule, "?releaseShadows@W3DLaserDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot12, DrawableModule, "?allocateShadows@W3DLaserDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, DrawableModule, "?rva0074FF80@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot14, DrawableModule, "?setHidden@DrawModule@@UAEX_N@Z" )
	BFME_TABLE_SLOT( tableSlot15, DrawableModule, "?m@Gen_0074ffa0@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot16, DrawableModule, "?rva0074FFC0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot17, DrawableModule, "?rva0074FFB0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot18, DrawableModule, "?noop@Rva0074FFD0Object@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot19, DrawableModule, "?rva0074FFE0@DrawModule@@UAEXM@Z" )
	BFME_TABLE_SLOT( tableSlot20, DrawableModule, "?rva0074FFF0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot21, DrawableModule, "?rva00750000@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot22, DrawableModule, "?callTwo@Rva00750010@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot23, DrawableModule, "?rva00750020@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot24, DrawableModule, "?rva00750030@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( tableSlot25, DrawableModule, "?rva00750040@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot26, DrawableModule, "?rva00750050@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot27, DrawableModule, "?rva00750060@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot28, DrawableModule, "?rva00750070@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot29, DrawableModule, "?noop@Rva00750080Owner@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( tableSlot30, DrawableModule, "?rva00750090@DrawModule@@UAEXIII@Z" )
	BFME_TABLE_SLOT( tableSlot31, DrawableModule, "?rva007500A0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot32, DrawableModule, "?body@Rva00757B80Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot33, DrawableModule, "?Rva007500B0@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot34, DrawableModule, "?rva007500C0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot35, DrawableModule, "?body@Rva00757B90Body@@QAEXHHH@Z" )
	BFME_TABLE_SLOT( tableSlot36, DrawableModule, "?reactToGeometryChange@W3DLaserDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot37, DrawableModule, "?value@Rva00757BB0ByteConstant@@QBEEXZ" )
	BFME_TABLE_SLOT( tableSlot38, DrawableModule, "?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot39, DrawableModule, "?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot40, DrawableModule, "?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot41, DrawableModule, "?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot42, DrawableModule, "?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot43, DrawableModule, "?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot44, DrawableModule, "?getLaserDrawInterface@W3DLaserDraw@@UBEPBVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot45, DrawableModule, "?getLaserDrawInterface@W3DLaserDraw@@UAEPAVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( tableSlot46, DrawableModule, "?rva00750160@DrawModule@@UAEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot47, DrawableModule, "?Rva00750170GetFloat@@YAMXZ" )
	BFME_TABLE_SLOT( tableSlot48, DrawableModule, "?rva00750180@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot49, DrawableModule, "?rva00750190@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( tableSlot50, DrawableModule, "?rva007501A0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot51, DrawableModule, "?Rva007501B0Ret4@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot52, DrawableModule, "?Rva007501C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot53, DrawableModule, "?rva007501D0@DrawModule@@QAEXII@Z" )
	BFME_TABLE_SLOT( tableSlot54, DrawableModule, "?rva007501E0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot55, DrawableModule, "?rva007501F0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot56, DrawableModule, "?rva00750200@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot57, DrawableModule, "?rva00750210@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot58, DrawableModule, "?bfmeCondition4Callback@DrawModule@@QAEXXZ" )
};

extern void GameGetColorComponentsReal(
	Color color, Real *red, Real *green, Real *blue, Real *alpha);

W3DLaserDraw::W3DLaserDraw( Thing *thing, const ModuleData* moduleData ) :
	DrawModule( thing, moduleData ),
	m_line3D(NULL),
	m_textureVector(),
	m_textureAspectRatio(1.0f),
	m_selfDirty(TRUE),
	m_field28(0),
	m_field2c(1.0f),
	m_field30(m_moduleData->valueAtUnmodelled0048())
{
	const W3DLaserDrawModuleData *data = m_moduleData;
	const std::vector<AsciiString> *textureNames = &data->m_textureNames;

	m_params = data->m_params;

	Int numTextures = textureNames->size();
	for (Int i = 0; i < numTextures; i++)
	{
		Char *name = (textureNames->begin() + i)->str();
		BFMEWaterTrackTextureHandle handle = BFMEGetWaterTrackTexture(name, 0, 0);
		if (handle.m_texture)
		{
			SurfaceClass::SurfaceDescription surfaceDesc;
			handle.getSurfaceLevel().Get_Description(surfaceDesc);
			m_textureAspectRatio = (Real)surfaceDesc.Width/(Real)surfaceDesc.Height;
		}
		m_textureVector.push_back(handle);
	}

	Real innerRed, innerGreen, innerBlue, innerAlpha, outerRed, outerGreen, outerBlue, outerAlpha;
	GameGetColorComponentsReal( data->m_innerColor, &innerRed, &innerGreen, &innerBlue, &innerAlpha );
	GameGetColorComponentsReal( data->m_outerColor, &outerRed, &outerGreen, &outerBlue, &outerAlpha );

	m_line3D = new SegmentedLineClass *[ data->m_segments * data->m_numBeams ];

	for( UnsignedInt segment = 0; segment < data->m_segments; segment++ )
	{
		for( Int i = data->m_numBeams - 1; i >= 0; i-- )
		{
			Int index = segment * data->m_numBeams + i;

			Real red, green, blue, alpha, width;

			if( data->m_numBeams == 1 )
			{
				width = data->m_innerBeamWidth;
				alpha = innerAlpha;
				red = innerRed * innerAlpha;
				green = innerGreen * innerAlpha;
				blue = innerBlue * innerAlpha;
			}
			else
			{
				Real scale = i / ( data->m_numBeams - 1.0f);

				width		= data->m_innerBeamWidth	+ scale * (data->m_outerBeamWidth - data->m_innerBeamWidth);
				alpha		= innerAlpha							+ scale * (outerAlpha - innerAlpha);
				red			= innerRed								+ scale * (outerRed - innerRed) * innerAlpha;
				green		= innerGreen							+ scale * (outerGreen - innerGreen) * innerAlpha;
				blue		= innerBlue								+ scale * (outerBlue - innerBlue) * innerAlpha;
			}

			m_line3D[ index ] = new SegmentedLineClass;

			SegmentedLineClass *line = m_line3D[ index ];
			if( line )
			{
				((Rva0094F960 *)line)->apply(m_textureVector.begin()->m_texture);
				line->Set_Shader( ShaderClass::_PresetAdditiveShader );
				line->Set_Width( width );
				line->Set_Color( Vector3( red, green, blue ) );
				line->Set_UV_Offset_Rate( Vector2(0.0f, data->m_scrollRate) );
				if( m_textureVector.begin()->m_texture )
				{
					line->Set_Texture_Mapping_Mode(SegLineRendererClass::TILED_TEXTURE_MAP);
				}

				W3DDisplay::m_3DScene->Add_Render_Object( line );

				line->Set_Visible( 1 );
			}

		}  // end for i

	} //end segment loop

}
