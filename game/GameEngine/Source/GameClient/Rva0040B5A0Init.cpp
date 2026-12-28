// ?init@Rva0040B5A0@@QAEXXZ
// cl: /O2 /Ob0 /Igame/Libraries/Source/WWVegas/WWLib

#include "ascii_string.h"

struct Triple
{
	int a, b, c;
};

struct CloudEffect;	// defined in Rva0040B7D0Assign.cpp, the global below

#define g_s0C (*(AsciiString *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x04))
extern "C" CloudEffect __identifier("?TheCloudEffectActive@@3UCloudEffect@@A");
#define g_rva0040b7d0_dst __identifier("?TheCloudEffectActive@@3UCloudEffect@@A")	// 0x012F1198, CloudEffect's first member
#define g_s10 (*(AsciiString *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x08))
#define g_f14 (*(float *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x0C))
extern float g_millisecondsToSeconds;
#define g_i18 (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x10))
extern const float g_01075954;
#define g_s20 (*(AsciiString *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x14))
#define g_i24 (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x18))
#define g_f28 (*(float *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x1C))

#define g_t2C (*(Triple *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x20))
#define g_i38 (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x2C))
#define g_i3C (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x30))
#define g_i48 (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x38))
#define g_b4C (*(char *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x3C))
#define g_b80 (*(char *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x3D))
#define g_b81 (*(char *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x3E))
#define g_i50 (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x40))
#define g_t54 (*(Triple *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x44))
#define g_i60 (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x50))
#define g_t64 (*(Triple *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x54))
#define g_i70 (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x60))
#define g_t74 (*(Triple *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x64))
#define g_i84 (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x70))
#define g_i88 (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x74))
#define g_i8C (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x78))
#define g_i90 (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x7C))
#define g_i94 (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x80))
#define g_i98 (*(int *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x84))
#define g_s9C (*(AsciiString *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x88))
#define g_012F11CC (*(float *)((char *)&__identifier("?TheCloudEffectActive@@3UCloudEffect@@A") + 0x34))
float g_010F0ADC = -0.01f;		// retail 0x010F0ADC holds 0xBC23D70A
extern const float g_01076C24;

float Cos(float);
float Sin(float);

class Rva0040B5A0
{
public:
	void init();
	char m_00[8];
	AsciiString m_08;
	AsciiString m_0C;
	AsciiString m_10;
	float m_14;
	float m_18;
	char m_1C[4];
	AsciiString m_20;
	int m_24;
	float m_28;
	Triple m_2C;
	int m_38;
	int m_3C;
	float m_40;
	float m_44;
	int m_48;
	char m_4C;
	char m_4D[3];
	int m_50;
	Triple m_54;
	int m_60;
	Triple m_64;
	int m_70;
	Triple m_74;
	char m_80;
	char m_81;
	char m_82[2];
	int m_84;
	int m_88;
	int m_8C;
	int m_90;
	int m_94;
	int m_98;
	AsciiString m_9C;
};

void Rva0040B5A0::init()
{
	m_08.StringBase<char>::set(*reinterpret_cast<const AsciiString *>(&g_rva0040b7d0_dst));
	m_0C.StringBase<char>::set(g_s0C);
	m_10.StringBase<char>::set(g_s10);
	m_14 = g_millisecondsToSeconds * g_f14;
	m_18 = (float)g_i18 * g_01075954;
	m_20.StringBase<char>::set(g_s20);
	m_24 = g_i24;
	m_28 = (float)(g_f28 * 0.001);
	m_2C = g_t2C;
	m_38 = g_i38;
	m_3C = g_i3C;
	m_48 = g_i48;
	m_4C = g_b4C;
	m_80 = g_b80;
	m_81 = g_b81;
	m_50 = g_i50;
	m_54 = g_t54;
	m_60 = g_i60;
	m_64 = g_t64;
	m_70 = g_i70;
	m_74 = g_t74;
	m_84 = g_i84;
	m_88 = g_i88;
	m_8C = g_i8C;
	m_90 = g_i90;
	m_94 = g_i94;
	m_98 = g_i98;
	m_9C.StringBase<char>::set(g_s9C);
	m_40 = (Cos(m_18) * g_012F11CC) * g_010F0ADC;
	m_44 = (Sin(m_18) * g_012F11CC) * g_01076C24;
}
