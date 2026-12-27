// ?init@Rva0040B5A0@@QAEXXZ
// cl: /O2 /Ob0 /Igame/Libraries/Source/WWVegas/WWLib

#include "ascii_string.h"

struct Triple
{
	int a, b, c;
};

struct CloudEffect;	// defined in Rva0040B7D0Assign.cpp, the global below

extern AsciiString g_s0C;
extern "C" CloudEffect __identifier("?TheCloudEffectActive@@3UCloudEffect@@A");
#define g_rva0040b7d0_dst __identifier("?TheCloudEffectActive@@3UCloudEffect@@A")	// 0x012F1198, CloudEffect's first member
extern AsciiString g_s10;
float g_f14 = 0;		// retail 0x012F11A4
extern float g_millisecondsToSeconds;
int g_i18 = 0;		// retail 0x012F11A8
extern const float g_01075954;
extern AsciiString g_s20;
int g_i24 = 0;
float g_f28 = 0;		// retail 0x012F11B4

extern Triple g_t2C;
int g_i38 = 0;		// retail 0x012F11C4
int g_i3C = 0;		// retail 0x012F11C8
int g_i48 = 0;		// retail 0x012F11D0
char g_b4C = 0;		// retail 0x012F11D4
char g_b80 = 0;		// retail 0x012F11D5
char g_b81 = 0;		// retail 0x012F11D6
int g_i50 = 0;		// retail 0x012F11D8
extern Triple g_t54;
int g_i60 = 0;		// retail 0x012F11E8
extern Triple g_t64;
int g_i70 = 0;		// retail 0x012F11F8
extern Triple g_t74;
int g_i84 = 0;		// retail 0x012F1208
int g_i88 = 0;		// retail 0x012F120C
int g_i8C = 0;		// retail 0x012F1210
int g_i90 = 0;		// retail 0x012F1214
int g_i94 = 0;		// retail 0x012F1218
int g_i98 = 0;		// retail 0x012F121C
extern AsciiString g_s9C;
float g_012F11CC = 0;		// retail 0x012F11CC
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
