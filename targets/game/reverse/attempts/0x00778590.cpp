// ?rva00778590@W3DModelDraw@@QAE_NPBURva00778590State@@_NPAURva00778590Template@@@Z
// partial score=0.5433 date=2026-12-22
// cl: /Ibuild/wf/0x00778590/incS0b /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Open-BFME: W3DModelDraw model-state body, retail 0x00778590, 3986 bytes.
//
// OWNER. W3DModelDraw vtable slot 61 (+0xF4), shared by the six W3DModelDraw
// family tables (0x01122EA8, 0x01123390, 0x01123D38, 0x011256D0, 0x01125AB0,
// 0x011265B0); the only family override is W3DHordeModelDraw at 0x00755F70.
// Callers: 0x0076E8F1, 0x0076BD02 (rva00769720, through ILT 0x00009129),
// 0x0075C36A. The body reads m_moduleData at +0x04 and m_drawable at +0x08
// of the draw-module base, m_renderObject at +0x34 (witnessed layout).
// No surviving name proves the method spelling; the address token stands.
//
// Split TU in the W3DModelDrawAttachableSubModels.cpp pattern: the local
// W3DModelDraw view is private to this translation unit. No virtual member is
// DEFINED here, so no W3DModelDraw vtable COMDAT is emitted from this TU.
// turretNamesDiffer is copied from W3DModelDraw.cpp (matched static at
// 0x0075C240) because retail calls it with a compiler-private ABI.
//
// Donor guide: BFME 2 4be77618
// Code/Libraries/Source/WWVegas/WWLib/setModelStateRva000C4E23Farm.cpp,
// W3DScriptedModelDraw::setModelState (3-arg, 3553 B matched, EH exact):
// the same flow; member offsets, RenderObj slots, the FXBN bone prefix and
// the special-model path are BFME 1's own.
//
// Ported from the banked draft targets/game/reverse/attempts/0x00778590.cpp
// (probe shape 0.944, 3971 B). Banked verdicts carried forward:
//  * Structure decoded from all 1119 retail insns; EH states 0..0x15
//    reproduce in order: modelName(0), rebuild temps(1 + flags), resolve
//    temps(2,3), special-model path(4..9), random-texture path(0xA..0xC),
//    time-of-day path(0xD..0x13), bone-name temp(0x14), anim name(0x15).
//  * md+0x78 element stride is 20 (0x66666667 sar 3), not 0x28; md+0x6C is
//    0x2C; md+0x84 is one 0x2C record (copy ctor 0x754D00, dtor 0x753E80,
//    default ctor 0x754590, operator= 0x755610) whose first STLport string
//    must be non-empty for the drawable+0x264&0x200000 path.
//  * Known residues:
//    - Retail sets no EH state before the AsciiString compare (0x0005FEB0):
//      declaring that compare throw() reproduces flags=3 with one state
//      exactly, but flips the function's zero register from ebp to ebx
//      (shape 0.767), so this keeps the throwing declaration.
//    - Retail keeps arg3 in ebx from +0xA9 to the no-rebuild validate call
//      at +0xF07; retail spills the drawable to the dead flags slot
//      [esp+0x14]; the special-model path calls the out-of-line STLport
//      string dtor (0x41642D) while the time-of-day and bone paths inline it.
//    - Ledger callee names (Rva00774AA0Owner::method, Gen_007622C0::method,
//      Gen_00762380::method, the AnimSet push_back pin for vector<string>)
//      must replace the shim names before any link; their ABIs are in the
//      decls below.
//
// Mangled symbol: ?rva00778590@W3DModelDraw@@QAE_NPBURva00778590State@@_NPAURva00778590Template@@@Z
#include "string_base.h"
#include "ascii_string.h"
#include <string>
#include <vector>
#include <bitset>
#include <string.h>
#pragma intrinsic(strcpy)

struct Rva00778590Matrix { float m[12]; };

class Rva00778590HAnim
{
public:
	virtual void Delete_This();
	int NumRefs;
	void Release_Ref() { if (--NumRefs == 0) Delete_This(); }
};

class Rva00778590RenderObj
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
	virtual void Set_Transform(const Rva00778590Matrix &m);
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
	virtual void Set_Animation(Rva00778590HAnim *anim, float frame, int mode);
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
	void setReference(void *ref);
};

class Rva00778590Scene
{
public:
	virtual void slot000();
	virtual void slot004();
	virtual void Add_Render_Object(Rva00778590RenderObj *obj);
};
extern Rva00778590Scene *g_bfmeGlobPB;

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
	virtual void begin();
	virtual void slot64(); virtual void slot68();
	virtual Debug *stream(int a, int b);
};
extern Debug *TheBfmeAwakenDebug;
extern bool _bfme_debugReportingEnabled();
extern void _bfme_debugRecordCallsite(int kind);

struct Rva00778590ShadowInfo
{
	Rva00778590ShadowInfo() : m_sizeY2(20.0f), m_flagA0(false) {}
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

class Shadow
{
public:
	void bfmeSetABK(int color);
	__declspec(noinline) bool isEither() const { return m_state == 0x400 || m_state == 0x800; }
	void setOpacity(int value);
	void setOpacityFade(int a, int b, int c, int d, int e, int f, int g, int h);
	char m_pad0[4];
	bool m_4;
	bool m_5;
	char m_pad6[0x30 - 6];
	bool m_30;
	char m_pad31[3];
	int m_state;                                        // +0x34
};

class W3DShadowManager
{
public:
	Shadow *addShadow(Rva00778590RenderObj *robj, Rva00778590ShadowInfo *info, class Drawable *draw);
};
extern W3DShadowManager *g_bfmeGlobQE;

struct TerrainTracksRenderObjClass { char m_pad[0x14]; class Drawable *m_bound; };
class TerrainTracksRenderObjClassSystem
{
public:
	TerrainTracksRenderObjClass *bindTrack(Rva00778590RenderObj *robj, float length, const char *a, const char *b, const char *c);
};
extern TerrainTracksRenderObjClassSystem *g_Rva012F9D98;

struct Rva00778590WritableGlobalData { char m_pad[0x218]; int m_timeOfDay; int m_21C; bool m_220; };
extern Rva00778590WritableGlobalData *TheWritableGlobalData;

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

struct Rva00778590Template
{
	char m_pad0[0x4C];
	AsciiString m_shadowTexture;                        // +0x4C
	char m_pad50[0xC8 - 0x50];
	unsigned int m_kindBits;                            // +0xC8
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
	void bfmeFetch(int *opacity, int *fadeIn, int *a, int *fadeOut, int *b) const;
	bool isKindOf(int bit) const
	{
		return ((const _STL::bitset<192> *)((char *)this + 0xC8))->test(bit);
	}
};

struct Rva00778590ThingTemplate { char m_pad[0x20]; AsciiString m_name; };

class Drawable
{
public:
	float getScale() const;
	void setName(const AsciiString &name);
	bool isDrawableEffectivelyHidden() const;
	const Rva00778590ThingTemplate *getTemplate() const;
	const struct Rva00778590Template *getTemplateRec() const
	{
		if (!m_template)
			return 0;
		return (const struct Rva00778590Template *)m_template->getFinalOverride();
	}
	char m_pad0[4];
	Overridable *m_template;                            // +0x04
	char m_pad8[0xA8 - 8];
	int m_A8;
	char m_padAC[0x110 - 0xAC];
	unsigned char m_110;
	char m_pad111[0x240 - 0x111];
	char m_240[0x264 - 0x240];
	unsigned int m_264;
	char m_pad268[0x2F0 - 0x268];
	int m_timeOfDay;                                    // +0x2F0
};

struct Rva007701C0Element
{
	AsciiString m_name;
	_STL::vector<AsciiString> m_vector04;
	int m_word10;
};

struct Rva00778590Rec
{
	Rva00778590Rec();
	Rva00778590Rec(const Rva00778590Rec &that);
	~Rva00778590Rec();
	Rva00778590Rec &operator=(const Rva00778590Rec &that);
	_STL::string m_name;
	_STL::string m_subName;
	int m_18[3];
	int m_timeOfDay;
	int m_28;
};

struct Rva00778590Bones { void **m_begin; void **m_end; };

struct W3DModelDrawModuleData
{
	char m_pad0[0x30];
	Rva00778590Bones m_bones;                           // +0x30
	char m_pad38[0x3C - 0x38];
	AsciiString m_trackTexture;                         // +0x3C
	int m_40;
	AsciiString m_track44;
	AsciiString m_track48;
	char m_pad4C[0x6C - 0x4C];
	_STL::vector<Rva00778590Rec> m_timeOfDayModels;     // +0x6C
	_STL::vector<Rva007701C0Element> m_randomTextures;  // +0x78
	Rva00778590Rec m_specialModel;                      // +0x84
	char m_padB0[0xFC - 0xB0];
	bool m_FC;
	bool m_FD;
	bool m_FE;
	bool m_FF;
	char m_pad100[0x10C - 0x100];
	bool m_10C;
	char m_pad10D[0x130 - 0x10D];
	bool m_130;
	char m_pad131[2];
	bool m_133;
};

struct Rva00778590State
{
	AsciiString getModelName() const;
	AsciiString getModelName(int timeOfDay) const;
	char m_pad0[0x38];
	bool m_38;
	char m_pad39[3];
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
	void validate(Rva00778590RenderObj *robj, float scale, Rva00778590Bones *bones, Rva00778590Template *rec, int timeOfDay) const;
};

static bool turretNamesDiffer(const Rva00778590State *a, const Rva00778590State *b)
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
extern void _Gen_0075FB90(const Rva00778590State *state, Rva00778590Template *rec, Rva00778590RenderObj *robj);
extern Rva00778590RenderObj *Create_Render_Obj(const char *name, float scale, int color);
extern Rva00778590RenderObj *Rva009004A0CreateRenderObject(const char *name, float scale, int color,
	_STL::vector<_STL::string> *originals, _STL::vector<_STL::string> *replacements, _STL::vector<int> *values);
extern Rva00778590RenderObj *Rva009016A0CreateRenderObject(const char *name, float scale, int color,
	_STL::vector<_STL::string> *none, _STL::vector<_STL::string> *names, _STL::vector<_STL::string> *subNames, int extra);
extern Rva00778590HAnim *Get_HAnim(const char *name);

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
	W3DModelDrawModuleData *m_moduleData;
	Drawable *m_drawable;
};

class W3DModelDraw : public Rva00778590DrawModule, public Rva00778590DrawInterface
{
public:
	bool rva00778590(const Rva00778590State *newState, bool force, Rva00778590Template *tmplRec);

	void stopParticles(bool b);
	void nukeCurrentRender(Rva00778590Matrix *xform);
	AsciiString resolveModelVariant(const AsciiString &name);
	void collect(int count, _STL::vector<_STL::string> *originals, _STL::vector<_STL::string> *replacements, _STL::vector<int> *values);
	void rva00769720();
	void rebuildWeaponRecoilInfo(Rva00778590Template *rec);
	void rva0076CB10();

	const Rva00778590State *m_curState;                 // +0x10
	char m_pad14[0x24 - 0x14];
	int m_hexColor;                                     // +0x24
	char m_pad28[4];
	bool m_2C;
	bool m_2D;
	bool m_2E;
	bool m_2F;
	char m_pad30[4];
	Rva00778590RenderObj *m_renderObject;               // +0x34
	AsciiString m_38;                                   // +0x38
	Shadow *m_shadow;                                   // +0x3C
	char m_pad40[4];
	TerrainTracksRenderObjClass *m_trackRenderObject;   // +0x44
	char m_pad48[4];
	_STL::vector<int> m_4C;                             // +0x4C
	_STL::vector<int> m_58;                             // +0x58
	char m_pad64[0xA0 - 0x64];
	int m_A0;
	int m_A4;
	char m_padA8[0x13C - 0xA8];
	_STL::vector<_STL::string> m_boneNames;             // +0x13C
	char m_pad148[0x171 - 0x148];
	bool m_171;
	char m_pad172[0x22C - 0x172];
	void *m_22C;
};

bool W3DModelDraw::rva00778590(const Rva00778590State *newState, bool force, Rva00778590Template *tmplRec)
{
	if (m_moduleData->m_133 && m_A0 != 0)
		return false;
	if (newState == 0)
		return false;

	getDrawable()->setName(newState->m_3C);
	bool changed = m_A0 != m_A4;
	m_A0 = m_A4;
	if (m_curState != 0 && m_curState == newState && !changed && !force)
		return false;

	if (!(m_drawable->m_110 & 8))
		m_2C = true;
	stopParticles(true);
	_Gen_0075FB90(newState, tmplRec, m_renderObject);

	AsciiString modelName;
	bool rebuild = m_curState == 0
		|| rva00778590NamesDiffer(newState->getModelName(), m_curState->getModelName())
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

		Rva00778590Matrix transform;
		nukeCurrentRender(&transform);

		Drawable *draw = m_drawable;
		modelName = resolveModelVariant(newState->getModelName(draw->m_timeOfDay));

		int randomTextureCount = m_moduleData->m_randomTextures.size();
		int timeOfDayCount = m_moduleData->m_timeOfDayModels.size();
		m_38 = "";

		if ((newState->getModelName(draw->m_timeOfDay)).isEmpty())
		{
			m_renderObject = 0;
		}
		else if ((m_drawable->m_264 & 0x200000) && !m_moduleData->m_specialModel.m_name.empty())
		{
			_STL::vector<_STL::string> names;
			_STL::vector<_STL::string> subNames;
			_STL::vector<_STL::string> none;
			Rva00778590Rec rec(m_moduleData->m_specialModel);
			m_38 = rec.m_name.c_str();
			names.push_back(rec.m_name.c_str());
			subNames.push_back(rec.m_subName.c_str());
			m_renderObject = Rva009016A0CreateRenderObject(modelName.str(), draw->getScale(), m_hexColor, &none, &names, &subNames, rec.m_28);
		}
		else if (randomTextureCount != 0)
		{
			_STL::vector<_STL::string> replacements;
			_STL::vector<_STL::string> originals;
			_STL::vector<int> values;
			collect(0xff, &originals, &replacements, &values);
			m_renderObject = Rva009004A0CreateRenderObject(modelName.str(), draw->getScale(), m_hexColor, &originals, &replacements, &values);
		}
		else if (timeOfDayCount > 0)
		{
			bool found = false;
			Rva00778590Rec rec;
			for (const Rva00778590Rec *it = m_moduleData->m_timeOfDayModels.begin(); it != m_moduleData->m_timeOfDayModels.end(); ++it)
			{
				Rva00778590Rec cur(*it);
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
				m_renderObject = Rva009016A0CreateRenderObject(modelName.str(), draw->getScale(), m_hexColor, &none, &names, &subNames, rec.m_28);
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
				(*TheBfmeAwakenDebug->stream(0, 0) << "Unable to create render object " << modelName
					<< " for " << draw->getTemplate()->m_name << "\n").flush(2);
			}
		}

		if (m_renderObject != 0)
		{
			m_boneNames.erase(m_boneNames.begin(), m_boneNames.end());
			for (int i = 0; i < m_renderObject->Get_Num_Bones(); ++i)
			{
				const char *boneName = m_renderObject->Get_Bone_Name(i);
				if (boneName != 0 && _strnicmp(boneName, "FXBN", 4) == 0)
					m_boneNames.push_back(_STL::string(boneName));
			}
		}

		rva00769720();
		newState->validate(m_renderObject, draw->getScale(), &m_moduleData->m_bones, tmplRec, draw->m_timeOfDay);
		rebuildWeaponRecoilInfo(tmplRec);

		const Rva00778590Template *thingTmpl = draw->getTemplateRec();
		if (thingTmpl != 0 && m_renderObject != 0 && (thingTmpl->isKindOf(8) || thingTmpl->isKindOf(10)))
			m_renderObject->slot1C0(1);

		if (m_renderObject != 0 && TheWritableGlobalData->m_220 && m_trackRenderObject == 0 && g_Rva012F9D98 != 0
			&& !m_moduleData->m_trackTexture.isEmpty())
		{
			m_trackRenderObject = g_Rva012F9D98->bindTrack(m_renderObject, 10.0f, m_moduleData->m_trackTexture.str(),
				m_moduleData->m_track44.str(), m_moduleData->m_track48.str());
			if (m_trackRenderObject != 0)
				m_trackRenderObject->m_bound = draw;
		}

		if (newState->m_shadowType != 0)
		{
			if (m_renderObject != 0 && g_bfmeGlobQE != 0 && !m_moduleData->m_FF)
			{
				Rva00778590ShadowInfo info;
				strcpy(info.m_name, newState->m_shadowTexture.str());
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
				m_shadow = g_bfmeGlobQE->addShadow(m_renderObject, &info, draw);
				if (m_shadow != 0)
				{
					m_shadow->m_5 = m_2D;
					m_shadow->m_4 = m_2E && !m_2F;
					m_shadow->m_30 = newState->m_shadowFlagEE;
					if (newState->m_shadowHasColor)
						m_shadow->bfmeSetABK(m_hexColor);
					if (m_shadow->isEither())
					{
						m_shadow->setOpacity(newState->m_shadowOpacity);
						m_shadow->setOpacityFade(0, -1, newState->m_shadowOpacity, (int)(newState->m_shadowFadeIn * 30.0f),
							newState->m_shadowD8, -1, (int)(newState->m_shadowFadeOut * 30.0f), newState->m_shadowE0);
					}
					else
						m_shadow->setOpacity(newState->m_shadowD8);
				}
			}
		}
		else
		{
			Rva00778590RenderObj *robj = m_renderObject;
			if (robj != 0 && g_bfmeGlobQE != 0 && thingTmpl != 0 && thingTmpl->m_shadowType != 0 && !m_moduleData->m_FF)
			{
				Rva00778590ShadowInfo info;
				strcpy(info.m_name, thingTmpl->m_shadowTexture.str());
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
				m_shadow = g_bfmeGlobQE->addShadow(robj, &info, draw);
				if (m_shadow != 0)
				{
					m_shadow->m_5 = m_2D;
					m_shadow->m_4 = m_2E && !m_2F;
					m_shadow->m_30 = thingTmpl->m_shadowFlag48F;
					if (thingTmpl->m_shadowHasColor)
						m_shadow->bfmeSetABK(m_hexColor);
					int opacity, d8, e0;
					int fadeIn, fadeOut;
					thingTmpl->bfmeFetch(&opacity, &fadeIn, &d8, &fadeOut, &e0);
					if (m_shadow->isEither())
					{
						m_shadow->setOpacity(opacity);
						m_shadow->setOpacityFade(0, -1, opacity, (int)(*(float *)&fadeIn * 30.0f),
							d8, -1, (int)(*(float *)&fadeOut * 30.0f), e0);
					}
					else
						m_shadow->setOpacity(d8);
				}
			}
		}

		if (m_renderObject != 0 && thingTmpl != 0)
		{
			if (m_moduleData->m_FC)
				m_renderObject->slot1C8(1);
			m_renderObject->slot1D0(m_moduleData->m_FD);
			rva0076CB10();
			m_renderObject->slot1A8(m_moduleData->m_130);
			g_bfmeGlobPB->Add_Render_Object(m_renderObject);
			m_renderObject->slot154(draw->m_240, 0);
			slot044(draw->m_A8);
			if (draw->isDrawableEffectivelyHidden() || wasHidden)
				slot038(1);
			m_2E = false;
			m_renderObject->Set_Transform(transform);
			slot0F0();
			if (m_moduleData->m_10C)
			{
				AsciiString animName;
				animName.format(AsciiString("%s.%s"), modelName.str(), modelName.str());
				Rva00778590HAnim *anim = Get_HAnim(animName.str());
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
		newState->validate(m_renderObject, m_drawable->getScale(), &m_moduleData->m_bones, tmplRec, m_drawable->m_timeOfDay);
	}

	m_171 = true;
	m_curState = newState;
	if (m_4C.begin() != m_4C.end() && m_58.begin() != m_58.end())
		ifc070();
	if (m_renderObject != 0 && m_22C != 0)
		m_renderObject->setReference(m_22C);
	return true;
}
