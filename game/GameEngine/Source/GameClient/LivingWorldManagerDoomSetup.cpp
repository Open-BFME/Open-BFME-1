// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/sweep /Iinputs/reference/shims/stringinline /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
//
// Doom rays and doom clouds of the living world map, retail 0x006164E0, 1010 bytes.
//
// Loads one ray model per level (1, 2, 4, ...) and hides it, then places the cloud
// models at random positions between two corners, each with random fade times.
//
// Reference: the BFME 2 body in Open-BFME-2 LivingWorldManagerDoomSetup.cpp. Manager
// fields and both visual layouts are address-derived.

#define _STLP_NO_EXCEPTIONS 1
#include <vector>
#include "Lib/BaseType.h"
#include "StringInline.h"

extern "C" __declspec(dllimport) int __cdecl sprintf(char *, const char *, ...);

class WWMath
{
public:
	static float Random_Float();
};

// The matched constructor at 0x0060BBD0 is recorded with this name for its argument.
class AsciiStringBG_Rva0060BBD0
{
public:
	AsciiStringBG_Rva0060BBD0(const char *text) : m_text(text) {}
	AsciiStringBG_Rva0060BBD0(const AsciiStringBG_Rva0060BBD0 &other) : m_text(other.m_text) {}
	~AsciiStringBG_Rva0060BBD0();

private:
	AsciiString m_text;
};

// Passed by value through a user-written copy constructor.
struct DoomPosition
{
	DoomPosition() {}
	DoomPosition(const DoomPosition &other) : x(other.x), y(other.y), z(other.z) {}
	float x, y, z;
};

// Copied one coordinate at a time, so the unused z of both corners is never read.
struct DoomBound
{
	__forceinline DoomBound() {}
	__forceinline DoomBound(const DoomBound &other) { x = other.x; y = other.y; z = other.z; }
	float x, y, z;
};

class RenderObjClass
{
public:
#define RENDER_SLOT(n) virtual void renderSlot##n();
	RENDER_SLOT(000) RENDER_SLOT(001) RENDER_SLOT(002) RENDER_SLOT(003)
	RENDER_SLOT(004) RENDER_SLOT(005) RENDER_SLOT(006) RENDER_SLOT(007)
	RENDER_SLOT(008) RENDER_SLOT(009) RENDER_SLOT(010) RENDER_SLOT(011)
	RENDER_SLOT(012) RENDER_SLOT(013) RENDER_SLOT(014) RENDER_SLOT(015)
	RENDER_SLOT(016) RENDER_SLOT(017) RENDER_SLOT(018) RENDER_SLOT(019)
	RENDER_SLOT(020) RENDER_SLOT(021) RENDER_SLOT(022) RENDER_SLOT(023)
	RENDER_SLOT(024) RENDER_SLOT(025) RENDER_SLOT(026) RENDER_SLOT(027)
	RENDER_SLOT(028) RENDER_SLOT(029) RENDER_SLOT(030) RENDER_SLOT(031)
	RENDER_SLOT(032) RENDER_SLOT(033) RENDER_SLOT(034) RENDER_SLOT(035)
	RENDER_SLOT(036) RENDER_SLOT(037) RENDER_SLOT(038) RENDER_SLOT(039)
	RENDER_SLOT(040) RENDER_SLOT(041) RENDER_SLOT(042) RENDER_SLOT(043)
	RENDER_SLOT(044) RENDER_SLOT(045) RENDER_SLOT(046) RENDER_SLOT(047)
	RENDER_SLOT(048) RENDER_SLOT(049) RENDER_SLOT(050) RENDER_SLOT(051)
	RENDER_SLOT(052) RENDER_SLOT(053) RENDER_SLOT(054) RENDER_SLOT(055)
	RENDER_SLOT(056) RENDER_SLOT(057) RENDER_SLOT(058) RENDER_SLOT(059)
	RENDER_SLOT(060) RENDER_SLOT(061) RENDER_SLOT(062) RENDER_SLOT(063)
	RENDER_SLOT(064) RENDER_SLOT(065) RENDER_SLOT(066) RENDER_SLOT(067)
	RENDER_SLOT(068) RENDER_SLOT(069) RENDER_SLOT(070) RENDER_SLOT(071)
	RENDER_SLOT(072) RENDER_SLOT(073) RENDER_SLOT(074) RENDER_SLOT(075)
	RENDER_SLOT(076) RENDER_SLOT(077) RENDER_SLOT(078) RENDER_SLOT(079)
	RENDER_SLOT(080) RENDER_SLOT(081) RENDER_SLOT(082) RENDER_SLOT(083)
	RENDER_SLOT(084) RENDER_SLOT(085) RENDER_SLOT(086) RENDER_SLOT(087)
	RENDER_SLOT(088) RENDER_SLOT(089) RENDER_SLOT(090) RENDER_SLOT(091)
	RENDER_SLOT(092) RENDER_SLOT(093) RENDER_SLOT(094) RENDER_SLOT(095)
	RENDER_SLOT(096) RENDER_SLOT(097) RENDER_SLOT(098) RENDER_SLOT(099)
#undef RENDER_SLOT
	virtual void renderSlot100(bool value);
};

void Rva00739B30(RenderObjClass *object, bool geometry);
bool Rva007397E0(void *object, float red, float green, float blue);

class Rva0060BEB0Object
{
public:
	virtual RenderObjClass *createRenderObject(AsciiString name);
	Rva0060BEB0Object(AsciiString name);

	char m_pad04[4];
	RenderObjClass *m_renderObject;
	char m_pad0c[0x1c];
	int m_field28;
	char m_pad2c[0x60];
	float m_opacity;
	char m_pad90[4];
	Coord3D m_scale;
	char m_padA0[12];
};

class Rva0060BBD0
{
public:
	virtual RenderObjClass *createRenderObject(AsciiString name);
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1c(DoomPosition position);
	Rva0060BBD0(AsciiStringBG_Rva0060BBD0 name);

	char m_pad04[4];
	RenderObjClass *m_renderObject;
	char m_pad0c[0x18];
	int m_field24;
	char m_gap28[4];
	int m_field2c;
	int m_field30;
	int m_field34;
	int m_field38;
	int m_field3c;
	int m_field40;
	int m_field44;
	int m_field48;
	char m_pad4c[0x30];
	unsigned char m_field7c;
	char m_pad7d[0x23];
};

class BfmeThingDY
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0c() = 0;
	void bfmeSetRectDY(int left, int right, int top, int bottom, int value);
};

class BfmeAnimationHolder
{
public:
	void applyScalePayload(float scale);
};

class Gen_00609320
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1c();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28(RenderObjClass *object);
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern "C" Gen_00609320 *__identifier("?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A");
#define g_bfmeStateDF __identifier("?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A")

class BfmeItemAM;

class BfmeLivingWorldManager
{
public:
	void rva006164e0();
	void rva00616240(BfmeItemAM *item, int which, int second);

private:
	char m_pad00[0x28];
	float m_cloudZ;
	char m_pad2c[0x94];
	AsciiString m_rayModel;
	char m_padC4[0x10];
	Coord3D m_rayScale;
	float m_rayOpacity;
	int m_rayLevels;
	char m_padE8[0x14];
	AsciiString m_cloudModel;
	int m_field100;
	int m_cloudCount;
	DoomBound m_cloudMin;
	DoomBound m_cloudMax;
	int m_cloudSpread;
	char m_pad124[0x1c];
	float m_cloudScale;
	char m_pad144[0xfc];
	_STL::vector<Rva0060BBD0 *> m_clouds;
	_STL::vector<Rva0060BEB0Object *> m_rays;
};

// Common head of the two visual classes.
struct DoomVisualHead
{
	virtual void slot00();
	int m_4;
	RenderObjClass *m_renderObject;

	RenderObjClass *getRenderObject() const { return m_renderObject; }
};

void BfmeLivingWorldManager::rva006164e0()
{
	Rva0060BEB0Object *visual;
	int count = 1;
	int level;
	for (level = m_rayLevels; level > 0; --level)
	{
		for (int index = 0; index < count; ++index)
		{
			char name[64];
			sprintf(name, "doomRays%02d", index);
			visual = new Rva0060BEB0Object(AsciiString(name));
			Rva0060BEB0Object *entry = visual;
			// Read through the common head: retail keeps these reads behind the stores.
			DoomVisualHead *head = reinterpret_cast<DoomVisualHead *>(entry);
			if (visual->createRenderObject(m_rayModel))
			{
				Rva00739B30(head->getRenderObject(), false);
				entry->m_field28 = 1;
				Rva007397E0(head->getRenderObject(), 0.0f, 0.0f, 0.0f);
				head->getRenderObject()->renderSlot100(true);
				entry->m_scale = m_rayScale;
				visual->m_opacity = m_rayOpacity;
				g_bfmeStateDF->slot28(head->getRenderObject());
				m_rays.push_back(entry);
			}
		}
		count *= 2;
	}

	DoomBound lo = m_cloudMin;
	DoomBound hi = m_cloudMax;
	int spread = m_cloudSpread;
	for (int j = 0; j < m_cloudCount; ++j)
	{
		char name[64];
		sprintf(name, "doomCloud%02d", j);
		Rva0060BBD0 *visual = new Rva0060BBD0(AsciiStringBG_Rva0060BBD0(name));
		Rva0060BBD0 *entry = visual;
		DoomVisualHead *head = reinterpret_cast<DoomVisualHead *>(entry);
		if (visual->createRenderObject(m_cloudModel))
		{
			Rva00739B30(head->getRenderObject(), false);
			DoomPosition position;
			position.x = WWMath::Random_Float() * (hi.x - lo.x) + lo.x;
			position.y = WWMath::Random_Float() * (hi.y - lo.y) + lo.y;
			position.z = m_cloudZ;
			float range = (float)spread;
			int base = (int)(WWMath::Random_Float() * range * 0.3f);
			visual->slot1c(position);
			entry->m_field7c = 1;
			visual->m_renderObject->renderSlot100(false);
			int a = (int)((WWMath::Random_Float() * (0.35f - 0.2f) + 0.2f) * range) + base;
			int b = (int)((WWMath::Random_Float() * (0.6f - 0.4f) + 0.4f) * range) + base;
			int c = (int)((WWMath::Random_Float() * (0.9f - 0.75f) + 0.75f) * range) + base;
			reinterpret_cast<BfmeThingDY *>(visual)->bfmeSetRectDY(base, a, b, c, 1);
			reinterpret_cast<BfmeAnimationHolder *>(visual)->applyScalePayload(m_cloudScale);
			Gen_00609320 *scene = g_bfmeStateDF;
			_ReadWriteBarrier();
			RenderObjClass *renderObject = visual->m_renderObject;
			scene->slot28(renderObject);
			m_clouds.push_back(entry);
			rva00616240(reinterpret_cast<BfmeItemAM *>(visual), 3, 0);
		}
	}
}

// Same address as the defined data row (dir32_addresses.csv).
