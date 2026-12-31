// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Open-BFME: W3DModelDraw model-state change, retail 0x00778590, 3986 bytes.
//
// OWNER. Slot 61 (+0xF4) of the six W3DModelDraw family tables (0x01122EA8,
// 0x01123390, 0x01123D38, 0x011256D0, 0x01125AB0, 0x011265B0); the only family
// override is W3DHordeModelDraw at 0x00755F70. This is the place of Zero Hour's
// W3DModelDraw::setModelState, and W3DScriptedModelDrawOnDrawableBoundToObject.cpp
// calls the same slot with (state, flag, state). The thunk order contradicts
// the plain setModelState spelling, so the address token stands.
//
// Flow, after the BFME 2 version of the same function: leave when nothing
// changes, stop particles and recoil effects, then either only revalidate the
// state or build a new render object (special model with texture lists, random
// textures, a model for the time of day, or the plain model), collect its BAT_
// bones, attach tracks and the shadow, and hand it to the scene.
//
// SPELLINGS THE BYTES DECIDE. The one-line getters (getDrawable, getModuleData,
// getModelSeed, get130) decide which of eax/ecx/edx is used after them. The
// second test of newState before m_shadowType keeps newState in ebx.
// No vtable is emitted from this file: the class views define no constructor.
#include "../../../../../../Libraries/Source/string/StringBase.h"
#include "ascii_string.h"
#include <string>
#include <vector>
#include <bitset>
#include <string.h>
#pragma intrinsic(strcpy)

class ProductionPrerequisite;
class S4Elem007746E0BodyView {};
extern "C" void __identifier( "??4BfmeRecESD@@QAEAAV0@ABV0@@Z" )() throw( ... );

namespace _STL {
template <> ProductionPrerequisite *vector<ProductionPrerequisite>::erase(ProductionPrerequisite *first, ProductionPrerequisite *last);
}

class Matrix3D { public: float m[12]; };

class HAnimClass
{
public:
	virtual void Delete_This();
	int NumRefs;
	void Release_Ref() { if (--NumRefs == 0) Delete_This(); }
};

class RenderObjClass
{
public:
	virtual void slot000();
	virtual void slot004();
	virtual void slot008();
	virtual void slot00C();
	virtual void slot010();
	virtual void slot014();
	virtual void slot018();
	virtual void slot01C();
	virtual void slot020();
	virtual void slot024();
	virtual void slot028();
	virtual void slot02C();
	virtual void slot030();
	virtual void slot034();
	virtual void slot038();
	virtual void slot03C();
	virtual void slot040();
	virtual void slot044();
	virtual void slot048();
	virtual void slot04C();
	virtual void slot050();
	virtual void Set_Transform(const Matrix3D &m);
	virtual void slot058();
	virtual void slot05C();
	virtual void slot060();
	virtual void slot064();
	virtual void slot068();
	virtual void slot06C();
	virtual void slot070();
	virtual void slot074();
	virtual void slot078();
	virtual void slot07C();
	virtual void slot080();
	virtual void slot084();
	virtual void slot088();
	virtual void slot08C();
	virtual void slot090();
	virtual void slot094();
	virtual void slot098();
	virtual void slot09C();
	virtual void slot0A0();
	virtual void slot0A4();
	virtual void slot0A8();
	virtual void slot0AC();
	virtual void Set_Animation(HAnimClass *anim, float frame, int mode);
	virtual void slot0B4();
	virtual void slot0B8();
	virtual int Get_Num_Bones();
	virtual const char *Get_Bone_Name(int index);
	virtual void slot0C4();
	virtual void slot0C8();
	virtual void slot0CC();
	virtual void slot0D0();
	virtual void slot0D4();
	virtual void slot0D8();
	virtual void slot0DC();
	virtual void slot0E0();
	virtual void slot0E4();
	virtual void slot0E8();
	virtual void slot0EC();
	virtual void slot0F0();
	virtual void slot0F4();
	virtual void slot0F8();
	virtual void slot0FC();
	virtual void slot100();
	virtual void slot104();
	virtual void slot108();
	virtual void slot10C();
	virtual void slot110();
	virtual void slot114();
	virtual void slot118();
	virtual void slot11C();
	virtual void slot120();
	virtual void slot124();
	virtual void slot128();
	virtual void slot12C();
	virtual void slot130();
	virtual void slot134();
	virtual void slot138();
	virtual void slot13C();
	virtual void slot140();
	virtual void slot144();
	virtual void slot148();
	virtual void slot14C();
	virtual void slot150();
	virtual void slot154(const void *p, int b);
	virtual void slot158();
	virtual void slot15C();
	virtual void slot160();
	virtual void slot164();
	virtual void slot168();
	virtual void slot16C();
	virtual void slot170();
	virtual void slot174();
	virtual void slot178();
	virtual void slot17C();
	virtual void slot180();
	virtual void slot184();
	virtual void slot188();
	virtual int slot18C();
	virtual void slot190();
	virtual void slot194();
	virtual void slot198();
	virtual void slot19C();
	virtual void slot1A0();
	virtual void slot1A4();
	virtual void slot1A8(int v);
	virtual void slot1AC();
	virtual void slot1B0();
	virtual void slot1B4();
	virtual void slot1B8();
	virtual void slot1BC();
	virtual void slot1C0(int v);
	virtual void slot1C4();
	virtual void slot1C8(int v);
	virtual void slot1CC();
	virtual void slot1D0(int v);
};

class RTS3DScene
{
public:
	virtual void slot000();
	virtual void slot004();
	virtual void Add_Render_Object(RenderObjClass *obj);
};
class W3DDisplay { public: static RTS3DScene *m_3DScene; };

class Debug;
Debug &operator<<(Debug &debug, const StringBase<char> &str);
class Debug
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34();
	virtual Debug &operator<<(const char *s);
	virtual void slot3C(); virtual void slot40(); virtual void slot44(); virtual void slot48();
	virtual void flush(int kind);
	virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
};
class BfmeAwakenDebug
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
	virtual void begin();
	virtual void slot64(); virtual void slot68();
	virtual Debug *stream(int a, int b);
};
extern "C" BfmeAwakenDebug *__identifier("?g_Rva00F36E5C@@3PAXA");
#define TheBfmeAwakenDebug __identifier("?g_Rva00F36E5C@@3PAXA")
extern bool _bfme_debugReportingEnabled();
extern void _bfme_debugRecordCallsite(int kind);


// Shadow type test, known under its neutral owner name.
class Rva0075AF00
{
public:
	__declspec(noinline) int isEither() const { return m_type == 0x400 || m_type == 0x800; }
	char m_pad0[0x34];
	int m_type;
};

class Shadow
{
public:
	struct ShadowTypeInfo
	{
		ShadowTypeInfo() : m_sizeY2(20.0f), m_flagA0(false) {}
		char m_name[0x80];
		int m_type;
		bool m_allowUpdates;
		bool m_allowWorldAlign;
		float m_sizeX;
		float m_sizeY;
		float m_offsetX;
		float m_offsetY;
		float m_sizeX2;
		float m_sizeY2;
		bool m_flagA0;
	};

	void setColor(int color);
	void setOpacity(int value);
	void setOpacityFade(int a, int b, int c, int d, int e, int f, int g, int h);
	char m_pad0[4];
	void enableShadowRender(bool b) { m_isEnabled = b; }
	void enableShadowInvisible(bool b) { m_isInvisibleEnabled = b; }
	void setFlag30(bool b) { m_30 = b; }
	bool m_isEnabled;
	bool m_isInvisibleEnabled;
	char m_pad6[0x30 - 6];
	bool m_30;
	char m_pad31[3];
	int m_type;                                         // +0x34
};
// The defined body has another name; only its address is taken here.
extern "C" void __identifier("?bfmeSetABK@BfmeColourABK@@QAEXH@Z")() throw(...);
typedef void (Shadow::*SetColorBodyFn)(int);
static __forceinline SetColorBodyFn setColorBody()
{
	union { void (*symbol)(); SetColorBodyFn member; } body;
	body.symbol = &__identifier("?bfmeSetABK@BfmeColourABK@@QAEXH@Z");
	return body.member;
}

class W3DShadowManager
{
public:
	Shadow *addShadow(RenderObjClass *robj, Shadow::ShadowTypeInfo *info, class Drawable *draw);
};
extern W3DShadowManager *TheW3DShadowManager;

class TerrainTracksRenderObjClass { public: char m_pad[0x14]; class Drawable *m_bound; };
class TerrainTracksRenderObjClassSystem
{
public:
	TerrainTracksRenderObjClass *bindTrack(RenderObjClass *robj, float length, const char *a, const char *b, const char *c);
};
extern TerrainTracksRenderObjClassSystem *TheTerrainTracksRenderObjClassSystem;

struct BfmeGlobalData { char m_pad[0x218]; int m_timeOfDay; int m_21C; bool m_220; };
extern "C" BfmeGlobalData *__identifier("?TheWritableGlobalData@@3PAVGlobalData@@A");
#define TheWritableGlobalData __identifier("?TheWritableGlobalData@@3PAVGlobalData@@A")

class Overridable
{
public:
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}
	int m_0;
	Overridable *m_nextOverride;
};

class ThingTemplate
{
public:
	char m_pad0[0x20];
	AsciiString m_name;                                 // +0x20
	char m_pad24[0x4C - 0x24];
	bool shadowHasColor() const { return m_shadowHasColor; }
	const AsciiString &getShadowTextureName() const { return m_shadowTextureName; }
	AsciiString m_shadowTextureName;                        // +0x4C
	char m_pad50[0xC8 - 0x50];
	unsigned int m_kindof;                            // +0xC8
	char m_padCC[0x3C8 - 0xCC];
	float m_shadowSizeX;                                // +0x3C8
	float m_shadowSizeY;
	float m_shadowOffsetX;
	float m_shadowOffsetY;
	char m_pad3D8[0x3E0 - 0x3D8];
	float m_shadowSizeX2;                               // +0x3E0
	float m_shadowSizeY2;
	char m_pad3E8[0x482 - 0x3E8];
	unsigned short m_shadowType;                        // +0x482
	char m_pad484[0x48D - 0x484];
	bool m_shadowFlag48D;
	bool m_shadowHasColor;                              // +0x48E
	bool m_shadowFlag48F;
	bool isKindOf(int bit) const
	{
		return ((const _STL::bitset<192> *)((char *)this + 0xC8))->test(bit);
	}
};

class Thing { public: const ThingTemplate *getTemplate() const; };

class Drawable
{
public:
	float getScale() const;
	bool isDrawableEffectivelyHidden() const;
	const ThingTemplate *getTemplateRec() const
	{
		if (!m_template)
			return 0;
		return (const ThingTemplate *)m_template->getFinalOverride();
	}
	char m_pad0[4];
	Overridable *m_template;                            // +0x04
	char m_pad8[0xA8 - 8];
	bool testDrawableStatus(int m) const { return (m_status & m) != 0; }
	int getFlagsA8() const { return m_A8; }
	int m_A8;
	char m_padAC[0x110 - 0xAC];
	unsigned char m_status;
	char m_pad111[0x240 - 0x111];
	char m_240[0x264 - 0x240];
	unsigned int m_264;
	char m_pad268[0x2F0 - 0x268];
	int m_modelSeed;                                    // +0x2F0
	int getModelSeed() const { return m_modelSeed; }
};

struct Rva007701C0Element
{
	AsciiString m_name;
	_STL::vector<AsciiString> m_vector04;
	int m_word10;
};

class S4Elem007746E0
{
public:
	S4Elem007746E0();
	S4Elem007746E0(const S4Elem007746E0 &that);
	~S4Elem007746E0();
	__declspec( noinline ) S4Elem007746E0 &operator=( const S4Elem007746E0 & that )
	{
		// The matched body this call reaches, still filed under another name.
		union { void ( *symbol )(); S4Elem007746E0 & ( S4Elem007746E0BodyView::*member )( const S4Elem007746E0 & ); } call;
		call.symbol = &__identifier( "??4BfmeRecESD@@QAEAAV0@ABV0@@Z" );
		return ( ( ( S4Elem007746E0BodyView * )( void * )this )->*call.member )( that );
	}
	_STL::string m_name;
	_STL::string m_subName;
	int m_18[3];
	int m_timeOfDay;
	int m_28;
};

struct W3DModelDrawModuleData
{
	char m_pad0[0x30];
	const _STL::vector<AsciiString> &bones() const { return m_extraPublicBones; }
	_STL::vector<AsciiString> m_extraPublicBones;       // +0x30
	AsciiString m_trackTexture;                         // +0x3C
	int m_40;
	AsciiString m_track44;
	AsciiString m_track48;
	char m_pad4C[0x6C - 0x4C];
	_STL::vector<S4Elem007746E0> m_timeOfDayModels;     // +0x6C
	_STL::vector<Rva007701C0Element> m_randomTextures;  // +0x78
	S4Elem007746E0 m_specialModel;                      // +0x84
	const S4Elem007746E0 &getSpecial() const { return m_specialModel; }
	char m_padB0[0xFC - 0xB0];
	bool m_FC;
	bool m_FD;
	bool m_FE;
	bool m_FF;
	char m_pad100[0x10C - 0x100];
	bool getFlag130() const { return m_130; }
	bool m_10C;
	char m_pad10D[0x130 - 0x10D];
	bool m_130;
	char m_pad131[2];
	bool m_133;
};

struct Rva00774AA0DrawableBones;

// Callees that the ledger knows under neutral owner names.
class Gen_007622C0 { public: AsciiString method() const; };
class Gen_00762380 { public: AsciiString method(int seed) const; };
class Gen_0013CE90 { public: void bfmeFetch(int *opacity, int *fadeIn, int *a, int *fadeOut, int *b) const; };
class Rva00418B50Owner { public: void setName(const AsciiString &name); };
class Cleanup0076B550 { public: void stopParticles(bool b); };
class Rva007739F0Owner { public: AsciiString resolveModelVariant007739F0(const AsciiString &name); };
class TextureSelection007781C0 { public: void collect(int count, _STL::vector<_STL::string> *originals, _STL::vector<_STL::string> *replacements, _STL::vector<int> *values); };
class Rva0076CB10Owner { public: void run(); };
class Rva0091FC90Reference;
class Rva0091FC90Owner { public: void setReference(Rva0091FC90Reference *ref); };

struct ModelConditionInfo
{
	char m_pad0[0x38];
	bool m_38;
	char m_pad39[3];
	int d8() const { return m_shadowD8; }
	AsciiString m_3C;
	char m_pad40[0xB8 - 0x40];
	unsigned short m_shadowType;                        // +0xB8
	char m_padBA[2];
	AsciiString m_shadowTexture;                        // +0xBC
	float m_shadowSizeX;                                // +0xC0
	float m_shadowSizeY;
	float m_shadowOffsetX;
	float m_shadowOffsetY;
	int m_shadowOpacity;                                // +0xD0
	float m_shadowFadeIn;                               // +0xD4
	int m_shadowD8;
	float m_shadowFadeOut;                              // +0xDC
	int m_shadowE0;
	float m_shadowSizeX2;                               // +0xE4
	float m_shadowSizeY2;
	bool m_shadowFlagEC;
	bool m_shadowHasColor;                              // +0xED
	bool m_shadowFlagEE;
	void validateStuff(RenderObjClass *robj, float scale, const _STL::vector<AsciiString> &extraPublicBones, const ModelConditionInfo *recoilState, const Rva00774AA0DrawableBones &bones) const;
};

static bool turretNamesDiffer(const ModelConditionInfo *a, const ModelConditionInfo *b)
{
	struct RetailModelConditionInfo
	{
		struct TurretInfo
		{
			unsigned int m_turretAngleNameKey;
			unsigned int m_turretPitchNameKey;
			char m_padding[0x10];
		};
		char m_padding[0xf0];
		TurretInfo m_turrets[2];
		char m_paddingAfterTurrets[4];
		unsigned char m_validStuff;
	};
	if (!reinterpret_cast<const RetailModelConditionInfo *>(a)->m_validStuff ||
			!reinterpret_cast<const RetailModelConditionInfo *>(b)->m_validStuff)
		return true;
	for (int i = 0; i < 2; ++i)
		if (reinterpret_cast<const RetailModelConditionInfo *>(a)->m_turrets[i].m_turretAngleNameKey !=
				reinterpret_cast<const RetailModelConditionInfo *>(b)->m_turrets[i].m_turretAngleNameKey ||
				reinterpret_cast<const RetailModelConditionInfo *>(a)->m_turrets[i].m_turretPitchNameKey !=
				reinterpret_cast<const RetailModelConditionInfo *>(b)->m_turrets[i].m_turretPitchNameKey)
			return true;
	return false;
}

template <>
inline int StringBase<char>::compare(const char *str, int len) const
{
    const int myLen = m_data ? m_data->length : 0;
    const char *data = m_data ? &m_data->data[0] : "";
    int result = memcmp(data, str, myLen < len ? myLen : len);
    if (result == 0) {
        result = myLen - len;
    }
    return result;
}

template <>
inline __declspec(noinline) int StringBase<char>::compare(const StringBase<char> &str) const
{
    const int len = str.m_data ? str.m_data->length : 0;
    const char *data = str.m_data ? &str.m_data->data[0] : "";
    return compare(data, len);
}

static inline bool rva00778590NamesDiffer(const AsciiString &a, const AsciiString &b)
{
	return static_cast<const StringBase<char> &>(a).compare(static_cast<const StringBase<char> &>(b)) != 0;
}
extern "C" void __cdecl Gen_0075FB90(void *state, void *recoilState, void *robj);
extern RenderObjClass *Create_Render_Obj(const char *name, float scale, int color);
class Rva009004A0Object;
class Rva00900FF0VecOfVec;
class Gen_ve_001f9520;
extern Rva009004A0Object *Rva009004A0CreateRenderObject(const char *name, float scale, unsigned int color,
	const Rva00900FF0VecOfVec &originals, const Rva00900FF0VecOfVec &replacements, const _STL::vector<Gen_ve_001f9520 *> &values);
extern RenderObjClass *Rva009016A0(const char *name, float scale, int color,
	_STL::vector<_STL::string> &none, _STL::vector<_STL::string> &names, _STL::vector<_STL::string> &subNames, int extra);
extern HAnimClass *Get_HAnim(const char *name);

class Rva00778590DrawInterface
{
public:
	virtual void ifc000();
	virtual void ifc004();
	virtual void ifc008();
	virtual void ifc00C();
	virtual void ifc010();
	virtual void ifc014();
	virtual void ifc018();
	virtual void ifc01C();
	virtual void ifc020();
	virtual void ifc024();
	virtual void ifc028();
	virtual void ifc02C();
	virtual void ifc030();
	virtual void ifc034();
	virtual void ifc038();
	virtual void ifc03C();
	virtual void ifc040();
	virtual void ifc044();
	virtual void ifc048();
	virtual void ifc04C();
	virtual void ifc050();
	virtual void ifc054();
	virtual void ifc058();
	virtual void ifc05C();
	virtual void ifc060();
	virtual void ifc064();
	virtual void ifc068();
	virtual void ifc06C();
	virtual void ifc070();

};

template <>
inline bool StringBase<char>::isEmpty() const
{
    return m_data == 0 || m_data->length == 0;
}

class Rva00778590DrawModule
{
public:
	virtual void slot000();
	virtual void slot004();
	virtual void slot008();
	virtual void slot00C();
	virtual void slot010();
	virtual void slot014();
	virtual void slot018();
	virtual void slot01C();
	virtual void slot020();
	virtual void slot024();
	virtual void slot028();
	virtual void slot02C();
	virtual void slot030();
	virtual void slot034();
	virtual void slot038(int v);
	virtual void slot03C();
	virtual void slot040();
	virtual void slot044(int v);
	virtual void slot048();
	virtual void slot04C();
	virtual void slot050();
	virtual void slot054();
	virtual void slot058();
	virtual void slot05C();
	virtual void slot060();
	virtual void slot064();
	virtual void slot068();
	virtual void slot06C();
	virtual void slot070();
	virtual void slot074();
	virtual void slot078();
	virtual void slot07C();
	virtual void slot080();
	virtual void slot084();
	virtual void slot088();
	virtual void slot08C();
	virtual void slot090();
	virtual void slot094();
	virtual void slot098();
	virtual void slot09C();
	virtual void slot0A0();
	virtual void slot0A4();
	virtual void slot0A8();
	virtual void slot0AC();
	virtual void slot0B0();
	virtual void slot0B4();
	virtual void slot0B8();
	virtual void slot0BC();
	virtual void slot0C0();
	virtual void slot0C4();
	virtual void slot0C8();
	virtual void slot0CC();
	virtual void slot0D0();
	virtual void slot0D4();
	virtual void slot0D8();
	virtual void slot0DC();
	virtual void slot0E0();
	virtual void slot0E4();
	virtual void slot0E8();
	virtual void slot0EC();
	virtual void slot0F0();
	Drawable *getDrawable() const { return m_drawable; }
	const W3DModelDrawModuleData *getModuleData() const { return m_moduleData; }
	W3DModelDrawModuleData *m_moduleData;
	Drawable *m_drawable;
};

class W3DModelDraw : public Rva00778590DrawModule, public Rva00778590DrawInterface
{
public:
	RenderObjClass *getRenderObject() const { return m_renderObject; }
	void rva00769720();
	virtual bool rva00778590(const ModelConditionInfo *newState, bool force, const ModelConditionInfo *recoilState);	// slot 61, +0xF4

private:
	void nukeCurrentRender(Matrix3D *xform);
	void rebuildWeaponRecoilInfo(const ModelConditionInfo *state);
public:

	const ModelConditionInfo *m_curState;                 // +0x10
	char m_pad14[0x24 - 0x14];
	int m_hexColor;                                     // +0x24
	char m_pad28[4];
	bool m_2C;
	bool m_2D;
	bool m_2E;
	bool m_2F;
	char m_pad30[4];
	RenderObjClass *m_renderObject;               // +0x34
	AsciiString m_38;                                   // +0x38
	Shadow *m_shadow;                                   // +0x3C
	char m_pad40[4];
	TerrainTracksRenderObjClass *m_trackRenderObject;   // +0x44
	char m_pad48[4];
	_STL::vector<ProductionPrerequisite> m_4C;                             // +0x4C
	_STL::vector<int> m_58;                             // +0x58
	char m_pad64[0xA0 - 0x64];
	int m_A0;
	int m_A4;
	char m_padA8[0x13C - 0xA8];
	_STL::vector<_STL::string> m_boneNames;             // +0x13C
	char m_pad148[0x171 - 0x148];
	bool m_171;
	char m_pad172[0x22C - 0x172];
	Rva0091FC90Reference *m_22C;                        // +0x22C
};

bool W3DModelDraw::rva00778590(const ModelConditionInfo *newState, bool force, const ModelConditionInfo *recoilState)
{
	const W3DModelDrawModuleData *md0 = getModuleData();
	if (md0->m_133 && m_A0 != 0)
		return false;
	if (!newState)
		return false;
	((Rva00418B50Owner *)getDrawable())->setName(newState->m_3C);
	int a4 = m_A4;
	bool changed = m_A0 != a4;
	m_A0 = a4;
	if (m_curState != 0 && m_curState == newState && !changed && !force)
		return false;

	if (!getDrawable()->testDrawableStatus(8))
		m_2C = true;
	((Cleanup0076B550 *)this)->stopParticles(true);
	Gen_0075FB90((void *)newState, (void *)recoilState, m_renderObject);

	AsciiString modelName;
	bool rebuild = m_curState == 0
		|| rva00778590NamesDiffer(((const Gen_007622C0 *)newState)->method(), ((const Gen_007622C0 *)m_curState)->method())
		|| changed
		|| turretNamesDiffer(newState, m_curState)
		|| force;

	if (rebuild)
	{
		if (!newState->m_38)
			m_4C.erase(m_4C.begin(), m_4C.end());

		bool wasHidden = false;
		if (m_renderObject != 0)
			wasHidden = m_renderObject->slot18C() != 0;

		Matrix3D transform;
		nukeCurrentRender(&transform);

		Drawable *draw = getDrawable();
		modelName = ((Rva007739F0Owner *)this)->resolveModelVariant007739F0(((const Gen_00762380 *)newState)->method(draw->getModelSeed()));

		int randomTextureCount = getModuleData()->m_randomTextures.size();
		int timeOfDayCount = m_moduleData->m_timeOfDayModels.size();
		m_38 = "";

		if ((((const Gen_00762380 *)newState)->method(draw->getModelSeed())).isEmpty())
		{
			m_renderObject = 0;
		}
		else if ((getDrawable()->m_264 & 0x200000) && !m_moduleData->m_specialModel.m_name.empty())
		{
			_STL::vector<_STL::string> names;
			_STL::vector<_STL::string> subNames;
			_STL::vector<_STL::string> none;
			S4Elem007746E0 rec(getModuleData()->getSpecial());
			m_38 = rec.m_name.c_str();
			names.push_back(rec.m_name.c_str());
			subNames.push_back(rec.m_subName.c_str());
			m_renderObject = Rva009016A0(modelName.str(), draw->getScale(), m_hexColor, none, names, subNames, rec.m_28);
		}
		else if (randomTextureCount != 0)
		{
			_STL::vector<_STL::string> replacements;
			_STL::vector<_STL::string> originals;
			_STL::vector<int> values;
			((TextureSelection007781C0 *)this)->collect(0xff, &originals, &replacements, &values);
			m_renderObject = (RenderObjClass *)Rva009004A0CreateRenderObject(modelName.str(), draw->getScale(), m_hexColor,
				reinterpret_cast<const Rva00900FF0VecOfVec &>(originals), reinterpret_cast<const Rva00900FF0VecOfVec &>(replacements),
				reinterpret_cast<const _STL::vector<Gen_ve_001f9520 *> &>(values));
		}
		else if (timeOfDayCount > 0)
		{
			bool found = false;
			S4Elem007746E0 rec;
			for (const S4Elem007746E0 *it = getModuleData()->m_timeOfDayModels.begin(); it != getModuleData()->m_timeOfDayModels.end(); ++it)
			{
				S4Elem007746E0 cur(*it);
				if (TheWritableGlobalData->m_timeOfDay == cur.m_timeOfDay)
				{
					found = true;
					rec = cur;
					break;
				}
			}
			_STL::vector<_STL::string> names;
			_STL::vector<_STL::string> subNames;
			_STL::vector<_STL::string> none;
			m_38 = rec.m_name.c_str();
			names.push_back(rec.m_name.c_str());
			subNames.push_back(rec.m_subName.c_str());
			if (found)
				m_renderObject = Rva009016A0(modelName.str(), draw->getScale(), m_hexColor, none, names, subNames, rec.m_28);
			else
				m_renderObject = Create_Render_Obj(modelName.str(), draw->getScale(), m_hexColor);
		}
		else
		{
			m_renderObject = Create_Render_Obj(modelName.str(), draw->getScale(), m_hexColor);
			if (m_renderObject == 0 && _bfme_debugReportingEnabled())
			{
				_bfme_debugRecordCallsite(1);
				TheBfmeAwakenDebug->begin();
				(*TheBfmeAwakenDebug->stream(0, 0) << "ASSET ERROR: Model " << modelName
					<< " not found in drawable " << ((const Thing *)draw)->getTemplate()->m_name << "!").flush(2);
			}
		}

		if (m_renderObject != 0)
		{
			m_boneNames.clear();
			for (int i = 0; i < m_renderObject->Get_Num_Bones(); ++i)
			{
				const char *boneName = m_renderObject->Get_Bone_Name(i);
				if (boneName != 0 && _strnicmp(boneName, "BAT_", 4) == 0)
					m_boneNames.push_back(_STL::string(boneName));
			}
		}

		rva00769720();
		newState->validateStuff(m_renderObject, draw->getScale(), getModuleData()->bones(), recoilState,
			*reinterpret_cast<const Rva00774AA0DrawableBones *>(draw->getModelSeed()));
		rebuildWeaponRecoilInfo(recoilState);

		const ThingTemplate *const thingTmpl = draw->getTemplateRec();
		if (thingTmpl != 0 && m_renderObject != 0 && (thingTmpl->isKindOf(8) || thingTmpl->isKindOf(10)))
			m_renderObject->slot1C0(1);

		RenderObjClass *tr = m_renderObject;
		if (tr != 0 && TheWritableGlobalData->m_220 && m_trackRenderObject == 0 && TheTerrainTracksRenderObjClassSystem != 0
			&& !m_moduleData->m_trackTexture.isEmpty())
		{
			m_trackRenderObject = TheTerrainTracksRenderObjClassSystem->bindTrack(tr, 10.0f, m_moduleData->m_trackTexture.str(), m_moduleData->m_track44.str(), m_moduleData->m_track48.str());
			if (m_trackRenderObject != 0)
				m_trackRenderObject->m_bound = draw;
		}

		if (newState && newState->m_shadowType != 0) 
		{
			if (m_renderObject != 0 && TheW3DShadowManager != 0 && !getModuleData()->m_FF)
			{
				Shadow::ShadowTypeInfo info;
				{ const AsciiString &tx = newState->m_shadowTexture; strcpy(info.m_name, tx.str()); }
				info.m_type = newState->m_shadowType;
				info.m_allowUpdates = false;
				info.m_allowWorldAlign = true;
				info.m_sizeX = newState->m_shadowSizeX;
				info.m_sizeY = newState->m_shadowSizeY;
				info.m_offsetX = newState->m_shadowOffsetX;
				info.m_offsetY = newState->m_shadowOffsetY;
				info.m_sizeX2 = newState->m_shadowSizeX2;
				info.m_sizeY2 = newState->m_shadowSizeY2;
				info.m_flagA0 = newState->m_shadowFlagEC;
				m_shadow = TheW3DShadowManager->addShadow(m_renderObject, &info, draw);
				if (m_shadow != 0)
				{
					m_shadow->enableShadowInvisible(m_2D);
					m_shadow->enableShadowRender(m_2E && !m_2F);
					m_shadow->setFlag30(newState->m_shadowFlagEE);
					if (newState->m_shadowHasColor != false)
						(m_shadow->*setColorBody())(m_hexColor);
					if ((unsigned char)((const Rva0075AF00 *)m_shadow)->isEither())
					{
						m_shadow->setOpacity(newState->m_shadowOpacity);
						m_shadow->setOpacityFade(0, -1, newState->m_shadowOpacity, (int)(newState->m_shadowFadeIn * 0.03f),
							newState->m_shadowD8, -1, (int)(newState->m_shadowFadeOut * 0.03f), newState->m_shadowE0);
					}
					else
						m_shadow->setOpacity(newState->d8());
				}
			}
		}
		else
		{
			RenderObjClass *robj = m_renderObject;
			if (m_renderObject != 0 && TheW3DShadowManager != 0 && thingTmpl != 0 && thingTmpl->m_shadowType != 0 && !m_moduleData->m_FF)
			{
				Shadow::ShadowTypeInfo info;
				{ const AsciiString &tx = thingTmpl->getShadowTextureName(); strcpy(info.m_name, tx.str()); }
				info.m_type = thingTmpl->m_shadowType;
				info.m_allowUpdates = false;
				info.m_allowWorldAlign = true;
				info.m_sizeX = thingTmpl->m_shadowSizeX;
				info.m_sizeY = thingTmpl->m_shadowSizeY;
				info.m_offsetX = thingTmpl->m_shadowOffsetX;
				info.m_offsetY = thingTmpl->m_shadowOffsetY;
				info.m_sizeX2 = thingTmpl->m_shadowSizeX2;
				info.m_sizeY2 = thingTmpl->m_shadowSizeY2;
				info.m_flagA0 = thingTmpl->m_shadowFlag48D;
				m_shadow = TheW3DShadowManager->addShadow(robj, &info, draw);
				if (m_shadow != 0)
				{
					m_shadow->enableShadowInvisible(m_2D);
					m_shadow->enableShadowRender(m_2E && !m_2F);
					m_shadow->setFlag30(thingTmpl->m_shadowFlag48F);
					if (thingTmpl->shadowHasColor())
						(m_shadow->*setColorBody())(m_hexColor);
					int opacity, d8, e0;
					int fadeIn, fadeOut;
					((const Gen_0013CE90 *)thingTmpl)->bfmeFetch(&opacity, &fadeIn, &d8, &fadeOut, &e0);
					if ((unsigned char)((const Rva0075AF00 *)m_shadow)->isEither())
					{
						m_shadow->setOpacity(opacity);
						m_shadow->setOpacityFade(0, -1, opacity, (int)(*(float *)&fadeIn * 0.03f),
							d8, -1, (int)(*(float *)&fadeOut * 0.03f), e0);
					}
					else
						m_shadow->setOpacity(d8);
				}
			}
		}

		if (m_renderObject && thingTmpl)
		{
			if (getModuleData()->m_FC)
			{
				m_renderObject->slot1C8(1);
				m_renderObject->slot1D0(getModuleData()->m_FD);
			}
			((Rva0076CB10Owner *)this)->run();
			getRenderObject()->slot1A8(getModuleData()->getFlag130());
			W3DDisplay::m_3DScene->Add_Render_Object(m_renderObject);
			m_renderObject->slot154(draw->m_240, 0);
			slot044(draw->getFlagsA8());
			if (draw->isDrawableEffectivelyHidden() || wasHidden)
			{
				slot038(1);
				m_2E = false;
			}
			m_renderObject->Set_Transform(transform);
			slot0F0();
			if (getModuleData()->m_10C)
			{
				AsciiString animName;
				animName.format(AsciiString("%s.%s"), modelName.str(), modelName.str());
				HAnimClass *anim = Get_HAnim(animName.str());
				if (anim != 0)
				{
					m_renderObject->Set_Animation(anim, 0.0f, 1);
					anim->Release_Ref();
				}
			}
		}
	}
	else
	{
		newState->validateStuff(m_renderObject, m_drawable->getScale(), getModuleData()->bones(), recoilState,
			*reinterpret_cast<const Rva00774AA0DrawableBones *>(m_drawable->getModelSeed()));
	}

	m_171 = true;
	m_curState = newState;
	if (!m_4C.empty() && !m_58.empty())
		ifc070();
	if (m_renderObject != 0 && m_22C != 0)
		((Rva0091FC90Owner *)m_renderObject)->setReference(m_22C);
	return true;
}
