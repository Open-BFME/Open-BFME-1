// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2
// W3DScriptedModelDraw::onDrawableBoundToObject, retail 0x0076E7F0, 607 bytes of code
// plus the five-entry switch table at 0x0076EA50.
//
// The tail of Zero Hour's W3DModelDraw constructor, moved by BFME into the module
// callback that runs once the drawable has its object: find the default model
// state, apply it, start the fade-in, and show the fellowship badge.
//
// BFME 1 evidence: ILT 0x00022219 jumps here and sits in the six
// W3DScriptedModelDraw-family vtables; the thunk table order confirms this
// decorated name (tools/ilt_oracle.py: CONFIRMED exact). Offsets are read from
// this body and its matched callees. Fields without a proven role keep their
// offset in the name.

#include <string.h>
#include "ascii_string.h"
#include "matinfo.h"
#include "vertmaterial.h"

template <int N> class BitFlags
{
public:
	BitFlags() { memset(m_word, 0, sizeof(m_word)); }

	unsigned int m_word[10];
};
typedef BitFlags<117> ModelConditionFlags;

struct ModelConditionInfo;

class INIException
{
public:
	char *mFailureMessage;
	int m_argCount;
	INIException(int, const char *, ...);
	INIException(const INIException &other);
	~INIException();
};

class W3DModelDrawModuleData
{
public:
	const ModelConditionInfo *findBestInfo(const ModelConditionFlags &flags) const;	///< ILT 0x00005024
	const ModelConditionInfo *rva00765DC0(const ModelConditionFlags &flags) const;

	unsigned char m_unmodelled000[0x109];
	bool m_rvaField109;
	unsigned char m_unmodelled10A[0x124 - 0x10a];
	unsigned int m_fadeInFrames;					///< retail this+0x124
	bool m_emissiveFade;									///< retail this+0x128
	unsigned char m_unmodelled129[0x133 - 0x129];
	bool m_rvaField133;
};

class GameLODManager
{
public:
	unsigned char m_unmodelled0000[0x16c4];
	int m_rvaField16C4;
};
extern GameLODManager *TheGameLODManager;

enum KindOfType
{
	KINDOF_RVA_1C = 0x1c
};

class Player
{
public:
	unsigned char m_unmodelled000[0x297];
	bool m_rvaField297;
};

class Thing
{
public:
	bool isKindOf(KindOfType kind) const;
};

class Object : public Thing
{
public:
	Player *getControllingPlayer() const;
};

class Drawable
{
public:
	void bfmeDelayB(int frames);					///< fade in over this many frames
	Object *getObject() const { return m_object; }

	unsigned char m_unmodelled000[0xfc];
	Object *m_object;											///< retail this+0xfc
	unsigned char m_unmodelled100[0x110 - 0x100];
	unsigned int m_status;								///< retail this+0x110
};

class RenderObjClass
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	virtual void slot29();
	virtual void slot30();
	virtual void slot31();
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void slot35();
	virtual void slot36();
	virtual void slot37();
	virtual void slot38();
	virtual void slot39();
	virtual void slot40();
	virtual void slot41();
	virtual void slot42();
	virtual void slot43();
	virtual void slot44();
	virtual void slot45();
	virtual void slot46();
	virtual void slot47();
	virtual void slot48();
	virtual void slot49();
	virtual void slot50();
	virtual void slot51();
	virtual void slot52();
	virtual void slot53();
	virtual void slot54();
	virtual void slot55();
	virtual void slot56();
	virtual void slot57();
	virtual void slot58();
	virtual void slot59();
	virtual void slot60();
	virtual void slot61();
	virtual void slot62();
	virtual void slot63();
	virtual void slot64();
	virtual void slot65();
	virtual void slot66();
	virtual void slot67();
	virtual void slot68();
	virtual void slot69();
	virtual void slot70();
	virtual void slot71();
	virtual void slot72();
	virtual void slot73();
	virtual void slot74();
	virtual void slot75();
	virtual void slot76();
	virtual void slot77();
	virtual void slot78();
	virtual void slot79();
	virtual void slot80();
	virtual void slot81();
	virtual void slot82();
	virtual void slot83();
	virtual MaterialInfoClass *Get_Material_Info();	// +0x150
};

void Rva00739B30(RenderObjClass *object, bool flag);
bool Rva007397E0(void *object, float red, float green, float blue);

class ClientRoot4120
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual unsigned int getFrame();			// +0x68
};
extern ClientRoot4120 *TheGameClient;

class ObjectDrawInterface
{
public:
	virtual void interfaceSlot00();
	virtual void interfaceSlot01();
	virtual void interfaceSlot02();
	virtual void interfaceSlot03();
	virtual void interfaceSlot04();
	virtual void interfaceSlot05();
	virtual void interfaceSlot06();
	virtual void interfaceSlot07();
	virtual void interfaceSlot08();
	virtual void interfaceSlot09();
	virtual void interfaceSlot10();
	virtual void interfaceSlot11();
	virtual void interfaceSlot12();
	virtual void interfaceSlot13();
	virtual void interfaceSlot14();
	virtual void interfaceSlot15();
	virtual void interfaceSlot16();
	virtual void interfaceSlot17();
	virtual void interfaceSlot18();
	virtual void interfaceSlot19();
	virtual void interfaceSlot20();
	virtual void interfaceSlot21();
	virtual void interfaceSlot22();
	virtual void interfaceSlot23();
	virtual void interfaceSlot24();
	virtual void interfaceSlot25();
	virtual void interfaceSlot26();
	virtual void interfaceSlot27();
	virtual void interfaceSlot28();
	virtual void interfaceSlot29();
	virtual void showSubObject(const AsciiString &name, int unknown, int show, float a, float b);	// +0x78
};

class DrawModule
{
public:
	virtual void slot00();
	const W3DModelDrawModuleData *getModuleData() const { return m_moduleData; }
	Drawable *getDrawable() const { return m_drawable; }

	const W3DModelDrawModuleData *m_moduleData;		///< retail this+0x04
	Drawable *m_drawable;									///< retail this+0x08
};

struct State0076B800;
class Select0076B800
{
public:
	bool select(State0076B800 *state, bool force, int flags);
};

class W3DScriptedModelDraw : public DrawModule, public ObjectDrawInterface
{
public:
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	virtual void slot29();
	virtual void slot30();
	virtual void slot31();
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void slot35();
	virtual void slot36();
	virtual void slot37();
	virtual void slot38();
	virtual void slot39();
	virtual void slot40();
	virtual void slot41();
	virtual void slot42();
	virtual void slot43();
	virtual void slot44();
	virtual void slot45();
	virtual void slot46();
	virtual void slot47();
	virtual void slot48();
	virtual void slot49();
	virtual void slot50();
	virtual void slot51();
	virtual void slot52();
	virtual void slot53();
	virtual void slot54();
	virtual void slot55();
	virtual void slot56();
	virtual void slot57();
	virtual void slot58();
	virtual void slot59();
	virtual void slot60();
	virtual void setModelState(const ModelConditionInfo *info, int unknown, const ModelConditionInfo *animState);	// +0xf4
	virtual void onDrawableBoundToObject();

	unsigned char m_unmodelled010[0x34 - 0x10];
	RenderObjClass *m_renderObject;				///< retail this+0x34
	unsigned char m_unmodelled038[0xa0 - 0x38];
	int m_rvaFieldA0;
	int m_rvaFieldA4;
	unsigned char m_unmodelled0A8[0x210 - 0xa8];
	bool m_emissiveFade;									///< retail this+0x210
	unsigned int m_fadeFrames;						///< retail this+0x214
	unsigned int m_fadeElapsed;						///< retail this+0x218
	unsigned int m_fadeStartFrame;				///< retail this+0x21c
	Vector3 m_emissive;										///< retail this+0x220
	unsigned char m_unmodelled22C[0x230 - 0x22c];
	bool m_rvaField230;
};

static __forceinline int animationDetail(const Drawable *drawable)
{
	int level = TheGameLODManager->m_rvaField16C4;
	if (level != 4 && drawable && (drawable->m_status & 0x20))
		level = 1;
	switch (level)
	{
		case 0:
		case 1:
			return 2;
		case 2:
			return 1;
		case 3:
		case 4:
			return 0;
	}
	return 0;
}

// ?onDrawableBoundToObject@W3DScriptedModelDraw@@UAEXXZ
void W3DScriptedModelDraw::onDrawableBoundToObject()
{
	ModelConditionFlags emptyFlags;
	const W3DModelDrawModuleData *data = getModuleData();
	const ModelConditionInfo *info = data->findBestInfo(emptyFlags);
	if (!info)
		throw INIException(3, "*** ASSET ERROR: all draw modules must have a default model state");

	if (data->m_rvaField109)
		m_rvaFieldA4 = animationDetail(getDrawable());

	if (data->m_rvaField133 && m_rvaFieldA0 != 0)
		return;

	const ModelConditionInfo *animState = data->rva00765DC0(emptyFlags);
	setModelState(info, 0, animState);
	m_rvaField230 = false;
	((Select0076B800 *)this)->select((State0076B800 *)animState, false, 0);

	unsigned int fadeFrames = getModuleData()->m_fadeInFrames;
	if (getDrawable() && fadeFrames > 0)
	{
		m_emissiveFade = getModuleData()->m_emissiveFade;
		if (m_renderObject && m_emissiveFade)
		{
			MaterialInfoClass *materialInfo = m_renderObject->Get_Material_Info();
			if (materialInfo)
			{
				VertexMaterialClass *material = materialInfo->Get_Vertex_Material(0);
				if (material)
				{
					material->Get_Emissive(&m_emissive);
					material->Release_Ref();
				}
				materialInfo->Release_Ref();
			}
			Rva00739B30(m_renderObject, false);
			Rva007397E0(m_renderObject, 0.0f, 0.0f, 0.0f);
			m_fadeFrames = fadeFrames;
			m_fadeElapsed = 0;
			m_fadeStartFrame = TheGameClient->getFrame();
		}
		else
		{
			getDrawable()->bfmeDelayB(fadeFrames);
		}
	}

	Object *object = getDrawable()->getObject();
	if (object && object->isKindOf(KINDOF_RVA_1C))
	{
		Player *player = object->getControllingPlayer();
		if (player && !player->m_rvaField297)
			showSubObject(AsciiString("FELLOWSHIPBADGE"), 0, 1, 0.0f, 0.0f);
	}
}
