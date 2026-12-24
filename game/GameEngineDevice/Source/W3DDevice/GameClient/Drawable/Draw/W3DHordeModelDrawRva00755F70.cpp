// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Open-BFME: W3DHordeModelDraw model-state change, retail 0x00755F70, 2572 bytes.
//
// OWNER. The W3DHordeModelDraw override of slot 61 (+0xF4) of the W3DModelDraw
// tables; the base version is 0x00778590. This is the place of Zero Hour's
// W3DModelDraw::setModelState, but the thunk order contradicts that spelling,
// so the address token stands.
//
// Flow: leave when nothing changes, stop the particles, then either only
// revalidate the state or build a new render object (damaged model, model with
// texture lists, model for the time of day, or the plain model), collect its
// bones, attach tracks and the shadow, hand it to the scene, and last look up
// the name key and tell the horde interface.
//
// SPELLINGS THE BYTES DECIDE. draw and drawValue are one variable each for the
// whole body. The barrier test in the texture-list branch emits no code; it is
// a read of data that keeps data in edi and the loop iterator in ebp. The
// label before the second isKindOf keeps the two bit tests apart.
// No vtable is emitted from this file: the class views define no constructor.
#include <string.h>
#include <vector>
#include <string>
#include "ascii_string.h"

template <> int StringBase<char>::compare(const StringBase<char> &) const throw();

template <class T>
__declspec(noinline) bool StringBase<T>::isEmpty() const
{
	return m_data == 0 || m_data->length == 0;
}

extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > NarrowString;
typedef _STL::vector<NarrowString> NarrowStrings;
typedef _STL::vector<int> Indices;
class ProductionPrerequisite { public: void *m_words[2]; };

namespace _STL {
template <> ProductionPrerequisite *vector<ProductionPrerequisite>::erase(ProductionPrerequisite *, ProductionPrerequisite *);
template <> NarrowString *vector<NarrowString>::erase(NarrowString *, NarrowString *);
template <> void vector<NarrowString>::push_back(const NarrowString &);
template <> vector<NarrowString>::~vector();
template <> vector<int>::~vector();
}

class Matrix3D { public: float m_rows[3][4]; };
struct ModelConditionInfo;
class RenderObjClass;
class HAnimClass
{
public:
	virtual void Delete_This();
	void Release_Ref() { if (--m_refs == 0) Delete_This(); }
	int m_refs;
};

class RenderObjClass
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03(); virtual void slot04();
	virtual void slot05(); virtual void slot06(); virtual void slot07(); virtual void slot08(); virtual void slot09();
	virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13(); virtual void slot14();
	virtual void slot15(); virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20();
	virtual void Set_Transform(const Matrix3D &);
	virtual void slot22(); virtual void slot23(); virtual void slot24(); virtual void slot25(); virtual void slot26();
	virtual void slot27(); virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
	virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35(); virtual void slot36();
	virtual void slot37(); virtual void slot38(); virtual void slot39(); virtual void slot40(); virtual void slot41();
	virtual void slot42(); virtual void slot43();
	virtual void Set_Animation(HAnimClass *, float, int);
	virtual void slot45(); virtual void slot46();
	virtual int Get_Num_Bones();
	virtual const char *Get_Bone_Name(int);
	virtual void slot49(); virtual void slot50(); virtual void slot51(); virtual void slot52(); virtual void slot53();
	virtual void slot54(); virtual void slot55(); virtual void slot56(); virtual void slot57(); virtual void slot58();
	virtual void slot59(); virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63();
	virtual void slot64(); virtual void slot65(); virtual void slot66(); virtual void slot67(); virtual void slot68();
	virtual void slot69(); virtual void slot70(); virtual void slot71(); virtual void slot72(); virtual void slot73();
	virtual void slot74(); virtual void slot75(); virtual void slot76(); virtual void slot77(); virtual void slot78();
	virtual void slot79(); virtual void slot80(); virtual void slot81(); virtual void slot82(); virtual void slot83();
	virtual void slot84();
	virtual void setData(const void *, int);
	virtual void slot86(); virtual void slot87(); virtual void slot88(); virtual void slot89(); virtual void slot90();
	virtual void slot91(); virtual void slot92(); virtual void slot93(); virtual void slot94(); virtual void slot95();
	virtual void slot96(); virtual void slot97(); virtual void slot98(); virtual void slot99();
	virtual void Set_Hidden(bool);
	virtual void slot101(); virtual void slot102(); virtual void slot103(); virtual void slot104(); virtual void slot105();
	virtual void slot106(); virtual void slot107(); virtual void slot108(); virtual void slot109(); virtual void slot110();
	virtual void slot111();
	virtual void setFlag1C0(bool);
	virtual void slot113();
	virtual void setFlag1C8(bool);
	virtual void slot115();
	virtual void setValue1D0(int);
};

class S4Elem007746E0
{
public:
	S4Elem007746E0();
	S4Elem007746E0(const S4Elem007746E0 &);
	~S4Elem007746E0();
	S4Elem007746E0 &operator=(const S4Elem007746E0 &);
	NarrowString m_model;
	NarrowString m_text0C;
	NarrowString m_text18;
	unsigned int m_timeOfDay;
	int m_value28;
};

class Overridable
{
public:
	virtual ~Overridable();
	const Overridable *getFinalOverride() const;
	const Overridable *finalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}
	Overridable *m_nextOverride;
};

struct DrawTemplate
{
	unsigned int isKindOf(int kind) const { return m_kindOf[kind >> 5] & (1U << (kind & 31)); }
	char m_opaque000[0x4C];
	AsciiString m_shadowName;
	char m_opaque050[0xC8 - 0x50];
	unsigned int m_kindOf[6];
	char m_opaque0E0[0x3C8 - 0xE0];
	float m_shadowSizeX, m_shadowSizeY, m_shadowOffsetX, m_shadowOffsetY;
	char m_opaque3D8[8];
	float m_value3E0, m_value3E4;
	char m_opaque3E8[0x482 - 0x3E8];
	unsigned short m_shadowType;
};

class Drawable
{
public:
	const float getScale() const;
	bool isDrawableEffectivelyHidden() const;
	const DrawTemplate *getTemplate() const
	{
		if (!m_template)
			return 0;
		return (const DrawTemplate *)m_template->finalOverride();
	}
	unsigned int testModel(unsigned int bit) const { return m_modelFlags[bit >> 5] & (1U << (bit & 31)); }
	char m_opaque000[4];
	const Overridable *m_template;
	char m_opaque008[0xA8 - 8];
	unsigned int m_valueA8;
	char m_opaque0AC[0x110 - 0xAC];
	unsigned char m_status;
	char m_opaque111[0x240 - 0x111];
	char m_data240[0x10];
	unsigned int m_modelFlags[10];
	char m_opaque278[0x2F0 - 0x278];
	int m_value2F0;
};

class Gen_007622C0 { public: AsciiString method() const; };
class Gen_00762380 { public: AsciiString method(int) const; };
class Cleanup0076B550 { public: void stopParticles(bool); };
class Rva007739F0Owner { public: AsciiString resolveModelVariant007739F0(const AsciiString &); };
class Rva0076CB10Owner { public: void run(); };
class TextureSelection007781C0 { public: void collect(int count, NarrowStrings *, NarrowStrings *, Indices *); };
class Gen_00752E80 { public: int bfmeFirst() const; };
struct Rva00774AA0DrawableBones;
struct ModelConditionInfo
{
	void validateStuff(RenderObjClass *render, float scale, const _STL::vector<AsciiString> &extraPublicBones, const ModelConditionInfo *recoilState, const Rva00774AA0DrawableBones &bones) const;
};

class Rva009004A0Object;
class Rva00900FF0VecOfVec;
class Gen_ve_001f9520;
Rva009004A0Object *Rva009004A0CreateRenderObject(const char *name, float scale, unsigned int color,
	const Rva00900FF0VecOfVec &originals, const Rva00900FF0VecOfVec &replacements, const _STL::vector<Gen_ve_001f9520 *> &values);
class BfmeThingVGK;
BfmeThingVGK *CreateModifiedRenderObj00901B00(const char *, float, int, const char *, const char *, const char *, int);
RenderObjClass *Create_Render_Obj(const char *, float, int);
HAnimClass *Get_HAnim(const char *);

class Shadow
{
public:
	struct ShadowTypeInfo
	{
		ShadowTypeInfo() : m_valueC(20.0f), m_flagA0(false) {}
		char m_name[0x80];
		int m_type;
		bool m_flag84, m_flag85;
		float m_sizeX, m_sizeY, m_offsetX, m_offsetY, m_value98, m_valueC;
		bool m_flagA0;
	};
	char m_opaque00[4];
	bool m_enabled, m_invisible;
	void enableShadowRender(bool on) { m_enabled = on; }
	void enableShadowInvisible(bool on) { m_invisible = on; }
};
class W3DShadowManager { public: Shadow *addShadow(RenderObjClass *, Shadow::ShadowTypeInfo *, Drawable *); };
class TerrainTracksRenderObjClass { public: char m_opaque00[0x14]; Drawable *m_owner; };
class TerrainTracksRenderObjClassSystem { public: TerrainTracksRenderObjClass *bindTrack(RenderObjClass *, float, const char *, const char *, const char *); };
class RTS3DScene { public: virtual void slot00(); virtual void slot01(); virtual void Add_Render_Object(RenderObjClass *); };
class W3DDisplay { public: static RTS3DScene *m_3DScene; };
class GameLODManager { public: char m_opaque0000[0x170C]; int m_detail; };
class GlobalData { public: char m_opaque000[0x218]; unsigned int m_timeOfDay; char m_opaque21C[4]; bool m_makeTrackMarks; };
class NameKeyGenerator { public: int nameToKey(const char *); };

extern GameLODManager *TheGameLODManager;
extern GlobalData *TheWritableGlobalData;
extern W3DShadowManager *TheW3DShadowManager;
extern TerrainTracksRenderObjClassSystem *TheTerrainTracksRenderObjClassSystem;
extern NameKeyGenerator *TheNameKeyGenerator;
extern char g_bfmeDefault996[];

struct DetailRecord { bool m_flag; char m_opaque01[0x13]; };
inline int clampDetail(int value, int low, int high)
{
	if (value < low)
		value = low;
	else if (value > high)
		value = high;
	return value;
}
inline int getOpt(const GameLODManager *o) { return o->m_detail; }
inline int getDetail(int detail) { return clampDetail(detail - 1, 0, 2); }
class W3DHordeModelDrawModuleData
{
public:
	int count() const { return ((const Gen_00752E80 *)this)->bfmeFirst(); }
	char m_opaque000[0x30];
	const _STL::vector<AsciiString> &names30() const { return m_names30; }
	_STL::vector<AsciiString> m_names30;
	AsciiString m_trackFile;
	char m_opaque040[4];
	AsciiString m_trackLeft, m_trackRight;
	char m_opaque04C[0x6C - 0x4C];
	_STL::vector<S4Elem007746E0> m_variants;
	char m_opaque078[0x84 - 0x78];
	S4Elem007746E0 m_damaged;
	char m_opaque0B0[0xFC - 0xB0];
	bool m_flagFC;
	unsigned char m_valueFD;
	char m_opaque0FE[0x10C - 0xFE];
	bool m_defaultAnimation;
	char m_opaque10D[0x15C - 0x10D];
	DetailRecord m_detail[3];
};

class Named { public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03(); virtual void slot04(); virtual void slot05();
	virtual const char *getName();
};
class HordeModule
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03(); virtual void slot04();
	virtual void slot05(); virtual void slot06(); virtual void slot07(); virtual void slot08(); virtual void slot09();
	virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13(); virtual void slot14();
	virtual void slot15(); virtual void slot16();
	virtual void update44(unsigned int);
	virtual void slot18(); virtual void slot19(); virtual void slot20(); virtual void slot21(); virtual void slot22();
	virtual void slot23(); virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
	virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31(); virtual void slot32();
	virtual void slot33(); virtual void slot34(); virtual void slot35(); virtual void slot36(); virtual void slot37();
	virtual void slot38(); virtual void slot39(); virtual void slot40(); virtual void slot41(); virtual void slot42();
	virtual void slot43(); virtual void slot44(); virtual void slot45();
	virtual Named *getNamed();
	virtual void slot47(); virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
	virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55(); virtual void slot56();
	virtual void slot57(); virtual void slot58(); virtual void slot59();
	virtual void updateF0();
	W3DHordeModelDrawModuleData *m_data;
	Drawable *m_drawable;
	W3DHordeModelDrawModuleData *getModuleData() const { return m_data; }
};
class HordeInterface
{
public:
	virtual void islot00(); virtual void islot01(); virtual void islot02(); virtual void islot03(); virtual void islot04();
	virtual void islot05(); virtual void islot06(); virtual void islot07(); virtual void islot08(); virtual void islot09();
	virtual void islot10(); virtual void islot11(); virtual void islot12(); virtual void islot13(); virtual void islot14();
	virtual void islot15(); virtual void islot16(); virtual void islot17(); virtual void islot18(); virtual void islot19();
	virtual void islot20(); virtual void islot21(); virtual void islot22(); virtual void islot23(); virtual void islot24();
	virtual void islot25(); virtual void islot26(); virtual void islot27();
	virtual void finishState();
};
struct KeyHolder { char m_opaque00[8]; int m_key; };

__forceinline const char *textOf(const AsciiString &s) { const char *p = *(const char *const *)&s; return p ? p + 8 : ""; }
struct TextHeader { int m_refs; unsigned short m_length; };
inline bool isBlank(const AsciiString &s) { const TextHeader *p = *(const TextHeader *const *)&s; return p == 0 || p->m_length == 0; }
inline bool namesDiffer(const AsciiString &a, const AsciiString &b) { return a.compare(b) != 0; }

class W3DModelDraw : public HordeModule, public HordeInterface
{
	friend class W3DHordeModelDraw;
	void nukeCurrentRender(Matrix3D *);
public:
	void rva00769720();
	const ModelConditionInfo *m_curState;
	char m_opaque014[0x24 - 0x14];
	int m_color;
	char m_opaque028[4];
	bool m_flag2C, m_flag2D, m_flag2E, m_flag2F;
	char m_opaque030[4];
	RenderObjClass *m_renderObject;
	AsciiString m_modelText;
	Shadow *m_shadow;
	char m_opaque040[4];
	TerrainTracksRenderObjClass *m_track;
	char m_opaque048[4];
	_STL::vector<ProductionPrerequisite> m_elements4C;
	_STL::vector<ProductionPrerequisite> m_elements58;
	char m_opaque064[0xA0 - 0x64];
	int m_previousA0, m_currentA4;
	char m_opaque0A8[0x13C - 0xA8];
	NarrowStrings m_bones;
	char m_opaque148[0x171 - 0x148];
	bool m_changed171;
	char m_opaque172[0x27C - 0x172];
};

class W3DHordeModelDraw : public W3DModelDraw
{
public:
	virtual bool rva00755F70(const ModelConditionInfo *newState, bool force, const ModelConditionInfo *weaponState);	// slot 61, +0xF4
	KeyHolder *m_keyHolder;
};

bool W3DHordeModelDraw::rva00755F70(const ModelConditionInfo *newState, bool force, const ModelConditionInfo *weaponState)
{
	if (!newState)
		return false;
	bool changed = m_previousA0 != m_currentA4;
	m_previousA0 = m_currentA4;
	if (m_curState == newState && !changed && !force)
		return false;
	Drawable *draw = m_drawable;
	if (!(draw->m_status & 8))
		m_flag2C = true;
	((Cleanup0076B550 *)this)->stopParticles(true);

	int drawValue;
	const ModelConditionInfo *oldState = m_curState;
	W3DHordeModelDrawModuleData *data = getModuleData();
	if (oldState == 0
		|| namesDiffer(((Gen_007622C0 *)newState)->method(), ((Gen_007622C0 *)oldState)->method())
		|| changed || force)
	{
		m_elements4C.clear();
		Matrix3D matrix;
		nukeCurrentRender(&matrix);
		draw = m_drawable;
		AsciiString name(data->m_detail[getDetail(getOpt(TheGameLODManager))].m_flag
			? ((Gen_00762380 *)newState)->method((drawValue = draw->m_value2F0))
			: ((Gen_007622C0 *)newState)->method());
		if (isBlank(name))
			m_renderObject = 0;
		else
		{
			name = ((Rva007739F0Owner *)this)->resolveModelVariant007739F0(name);
			if (draw->testModel(0xB5) && !data->m_damaged.m_model.empty())
			{
				m_modelText = data->m_damaged.m_model.c_str();
				m_renderObject = (RenderObjClass *)CreateModifiedRenderObj00901B00(textOf(name), draw->getScale(), m_color, 0,
					data->m_damaged.m_model.c_str(), data->m_damaged.m_text0C.c_str(), data->m_damaged.m_value28);
			}
			else if (data->count() > 0)
			{
				if ((void *)data == (void *)&TheGameLODManager)
					_ReadWriteBarrier();
				else
					_ReadWriteBarrier();
				NarrowStrings replacements;
				NarrowStrings originals;
				Indices indices;
				((TextureSelection007781C0 *)this)->collect(data->count(), &originals, &replacements, &indices);
				m_renderObject = (RenderObjClass *)Rva009004A0CreateRenderObject(textOf(name), draw->getScale(), m_color,
					*(const Rva00900FF0VecOfVec *)&originals, *(const Rva00900FF0VecOfVec *)&replacements, *(const _STL::vector<Gen_ve_001f9520 *> *)&indices);
			}
			else if (!data->m_variants.empty())
			{
				bool found = false;
				S4Elem007746E0 selected;
				for (const S4Elem007746E0 *it = data->m_variants.begin(); it != data->m_variants.end(); ++it)
				{
					S4Elem007746E0 candidate(*it);
					if (TheWritableGlobalData->m_timeOfDay == candidate.m_timeOfDay)
					{
						found = true;
						selected = candidate;
						break;
					}
				}
				m_modelText = selected.m_model.c_str();
				if (found)
					m_renderObject = (RenderObjClass *)CreateModifiedRenderObj00901B00(textOf(name), draw->getScale(), m_color, 0,
						textOf(m_modelText), selected.m_text0C.c_str(), selected.m_value28);
				else
					m_renderObject = Create_Render_Obj(textOf(name), draw->getScale(), m_color);
			}
			else
				m_renderObject = Create_Render_Obj(textOf(name), draw->getScale(), m_color);

			if (m_renderObject)
			{
				m_bones.clear();
				for (int i = 0; i < m_renderObject->Get_Num_Bones(); ++i)
				{
					const char *bone = m_renderObject->Get_Bone_Name(i);
					if (bone && _strnicmp(bone, "BAT_", 4) != 0)
						m_bones.push_back(NarrowString(bone));
				}
			}
			rva00769720();
			drawValue = draw->m_value2F0;
			data = getModuleData();
			newState->validateStuff(m_renderObject, draw->getScale(), data->m_names30, weaponState,
				*(const Rva00774AA0DrawableBones *)drawValue);

			const DrawTemplate *definition = draw->getTemplate();
			if (definition && m_renderObject)
			{
				if (definition->isKindOf(8))
					goto setFlag;
checkSecondKind: ;
				if (definition->isKindOf(10))
				{
setFlag: ;
					m_renderObject->setFlag1C0(true);
				}
			}

			if (m_renderObject && TheWritableGlobalData->m_makeTrackMarks && !m_track && TheTerrainTracksRenderObjClassSystem)
			{
				if (!getModuleData()->m_trackFile.isEmpty())
				{
					W3DHordeModelDrawModuleData *info = getModuleData();
					m_track = TheTerrainTracksRenderObjClassSystem->bindTrack(m_renderObject, 10.0f,
						textOf(info->m_trackFile), textOf(info->m_trackLeft), textOf(info->m_trackRight));
					if (m_track)
						m_track->m_owner = draw;
				}
			}

			if (m_renderObject && TheW3DShadowManager && definition && definition->m_shadowType != 0)
			{
				Shadow::ShadowTypeInfo info;
				strcpy(info.m_name, textOf(definition->m_shadowName));
				info.m_type = definition->m_shadowType;
				info.m_flag84 = false;
				info.m_sizeX = definition->m_shadowSizeX;
				info.m_sizeY = definition->m_shadowSizeY;
				info.m_offsetX = definition->m_shadowOffsetX;
				info.m_offsetY = definition->m_shadowOffsetY;
				info.m_flag85 = true;
				info.m_value98 = definition->m_value3E0;
				info.m_valueC = definition->m_value3E4;
				m_shadow = TheW3DShadowManager->addShadow(m_renderObject, &info, draw);
				if (m_shadow)
				{
					m_shadow->enableShadowInvisible(m_flag2D);
					m_shadow->enableShadowRender(m_flag2E && !m_flag2F);
				}
			}

			if (m_renderObject && definition)
			{
				if (getModuleData()->m_flagFC)
				{
					m_renderObject->setFlag1C8(true);
					m_renderObject->setValue1D0(getModuleData()->m_valueFD);
				}
				((Rva0076CB10Owner *)this)->run();
				W3DDisplay::m_3DScene->Add_Render_Object(m_renderObject);
				m_renderObject->setData(draw->m_data240, 0);
				unsigned int value = draw->m_valueA8;
				update44(value);
				if (draw->isDrawableEffectivelyHidden())
				{
					m_renderObject->Set_Hidden(true);
					if (m_shadow)
						m_shadow->enableShadowRender(false);
					m_flag2E = false;
				}
				m_renderObject->Set_Transform(matrix);
				updateF0();
				if (getModuleData()->m_defaultAnimation)
				{
					AsciiString animationName;
					animationName.format("%s.%s", name.str(), name.str());
					HAnimClass *animation = Get_HAnim(animationName.str());
					if (animation)
					{
						m_renderObject->Set_Animation(animation, 0.0f, 1);
						animation->Release_Ref();
					}
				}
			}
		}
		Named *named = getNamed();
		m_keyHolder->m_key = TheNameKeyGenerator->nameToKey(named ? named->getName() : g_bfmeDefault996);
	}
	else
	{
		drawValue = m_drawable->m_value2F0;
		newState->validateStuff(m_renderObject, m_drawable->getScale(), getModuleData()->names30(), weaponState, *(const Rva00774AA0DrawableBones *)drawValue);
	}

	m_curState = newState;
	m_changed171 = true;
	if (!m_elements4C.empty() && !m_elements58.empty())
		finishState();
	return true;
}
