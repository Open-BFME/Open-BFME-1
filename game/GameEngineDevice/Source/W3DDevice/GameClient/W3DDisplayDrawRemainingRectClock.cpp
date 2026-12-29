// ?drawRemainingRectClock@W3DDisplay@@UAEXMMMMMK@Z
// ?bfmeDo1207@BfmeA1207@@QAEXABUBfmeV1207@@00000H@Z is pinned at 0x00024BCC (targets/game/reverse/symbols.csv), the five-byte ILT that game/gen_small/thunks_017.cpp already defines as ?j_00024bcc@@YAXXZ (matched gen-thunk, route 0x006EB070); nothing defines the name. Bind the call there.
#pragma comment(linker, "/alternatename:?bfmeDo1207@BfmeA1207@@QAEXABUBfmeV1207@@00000H@Z=?Add_Tri@Render2DClass@@QAEXABVVector2@@00000K@Z")

// Retail RVA 0x006ECA80; W3DDisplay vtable slot +0xCC (slot 51).
// Exact BFME body: 544 bytes, 14 relocations, verified by the limited fleet probe.
// The adjacent matched drawRectClock slot is +0xC8; this method owns the next slot.
// BfmeV1207 assignment and the four-byte x87 conversion helper preserve the
// native BFME codegen shape. The generated dump remains untouched.
// cl: /DNDEBUG /MD /EHsc

typedef unsigned long UnsignedInt;

struct BfmeV1207
{
	BfmeV1207() {}
	BfmeV1207(float x, float y) : X(x), Y(y) {}
	BfmeV1207 &operator=(const BfmeV1207 &v) { X = v.X; Y = v.Y; return *this; }
	float X;
	float Y;
};

typedef BfmeV1207 BfmeVector2;

class BfmeRender2D
{
private:
	unsigned char m_unmodelled_00[0x54];
	unsigned char m_texturingEnabled;

public:
	void disableTexturing() { m_texturingEnabled = 0; }
};

class BfmeA1207 : public BfmeRender2D
{
public:
	void bfmeDo1207(const BfmeV1207 &v0, const BfmeV1207 &v1,
		const BfmeV1207 &v2, const BfmeV1207 &uv0,
		const BfmeV1207 &uv1, const BfmeV1207 &uv2, int color);
};

class W3DDisplay
{
private:
	unsigned char m_unmodelled_04[0x160];
	BfmeA1207 *m_render2D;

public:
	virtual void drawRemainingRectClock(float startX, float startY, float width,
		float height, float percent, UnsignedInt color);
};

extern const float g_rva01075350;
extern float g_bfmeScaleBC;

extern float g_bfmeDefaultBU;

extern const float g_01076C24;
extern const float g_bfmeDisplayTwoPi = 6.28318548f;

extern "C" __declspec(dllimport) double __cdecl ceil(double value);
extern "C" double __cdecl sin(double value);
extern "C" double __cdecl cos(double value);
#pragma intrinsic(sin, cos)

inline long floatToLong(float value)
{
	long result;
	__asm { fld [value] }
	__asm { fistp [result] }
	return result;
}

void W3DDisplay::drawRemainingRectClock(float startX, float startY, float width,
	float height, float percent, UnsignedInt color)
{
	if (percent < g_rva01075350)
		percent = g_rva01075350;
	else if (percent > g_bfmeScaleBC)
		percent = g_bfmeScaleBC;

	float halfWidth = width * 0.5f;
	m_render2D->disableTexturing();
	float halfHeight = height * 0.5f;
	float centerX = halfWidth + startX;
	float centerY = halfHeight + startY;
	float negativeHalfHeight = -halfHeight;
	BfmeVector2 previous(0.0f, negativeHalfHeight);

	float fraction = g_bfmeDefaultBU - (g_01076C24 * percent);
	float angleRange = g_bfmeDisplayTwoPi;
	angleRange *= fraction;
	float maxHalf = (halfWidth > halfHeight) ? halfWidth : halfHeight;
	float countValue = maxHalf;
	countValue *= fraction;
	float countAsFloat = (float)ceil((double)(countValue * 4.0f));
	int count = floatToLong(countAsFloat);
	float angleStep = angleRange / (float)count;
	float angle = 0.0f;

	if (count > 0)
	{
		BfmeVector2 zero3(0.0f, 0.0f);
		BfmeVector2 zero2(0.0f, 0.0f);
		BfmeVector2 zero1(0.0f, 0.0f);
		BfmeVector2 center(centerX, centerY);

		int i = count;
		do
		{
			angle += angleStep;
			BfmeVector2 next;
			if (angle > g_rva01075350 && angle < g_bfmeDisplayTwoPi)
			{
				next.X = -(halfWidth * (float)sin((double)angle));
				next.Y = -(halfHeight * (float)cos((double)angle));
			}
			else
			{
				next.X = 0.0f;
				next.Y = negativeHalfHeight;
			}

			m_render2D->bfmeDo1207(
				center,
				BfmeVector2(centerX + previous.X, centerY + previous.Y),
				BfmeVector2(centerX + next.X, centerY + next.Y),
				zero1, zero2, zero3, color);
			previous = next;
		} while (--i);
	}
}
