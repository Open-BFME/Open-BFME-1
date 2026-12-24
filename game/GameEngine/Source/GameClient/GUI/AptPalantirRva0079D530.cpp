// ?rva0079D530@AptPalantir@@QAEXXZ
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWMath
// Retail 0x0079D530 (961 bytes): from the four corners of the palantir frame at
// +0x4DC it builds an outer (+0x544) and an inner (+0x564) copy, each corner
// moved along the bisector of its two edges by half the scaled image width.
#include <math.h>
#include <float.h>

struct FloatPairBase0079D530
{
	float x;
	float y;
};

class BfmeVec2CY : public FloatPairBase0079D530
{
public:
	BfmeVec2CY() {}
	BfmeVec2CY(const BfmeVec2CY &v) { x = v.x; y = v.y; }
	~BfmeVec2CY() {}
	float length() const { return (float)sqrt(x * x + y * y); }
	float toAngle() const { return (float)atan2(y, x); }
	bool IsExactlyEqualTo(const BfmeVec2CY &v) const { return x == v.x && y == v.y; }
};

// The matched subtraction at 0x0079CFF0, called through its thunk.
extern void j_00002dbf();
typedef BfmeVec2CY *(__cdecl *SubtractCall0079D530)(BfmeVec2CY *, BfmeVec2CY, const BfmeVec2CY &);
#define subtract0079CFF0 ((SubtractCall0079D530)j_00002dbf)

class Display
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual unsigned getWidth();
};
extern Display *TheDisplay;

struct ICoord2D0079D530
{
	int x;
	int y;
};

class Image
{
public:
	char pad00[0x24];
	ICoord2D0079D530 m_imageSize;
};

class AptPalantir
{
public:
	void rva0079D530();

private:
	char pad00[0x4dc];
	BfmeVec2CY m_points4dc[4];
	char pad4fc[0x20];
	const Image *m_image51c;
	char pad520[4];
	BfmeVec2CY m_coords524[4];
	BfmeVec2CY m_coords544[4];
	BfmeVec2CY m_coords564[4];
};

static inline float wrapAngle(float a)
{
	if (a < 0.0f)
		a = 6.2831855f - (float)fmod(-a, 6.2831855f);
	else
		a = (float)fmod(a, 6.2831855f);
	return a;
}

static inline float angleDifference(float a, float b)
{
	if (a < b)
		a += 6.2831855f;
	return a - b;
}

void AptPalantir::rva0079D530()
{
	float minimum = FLT_MAX;
	for (int i = 0; i < 4; i++)
	{
		int fallback = (i - 3);
		int next = (i + 1);
		if (next >= 4)
			next = fallback;
		BfmeVec2CY edge;
		subtract0079CFF0(&edge, BfmeVec2CY(m_points4dc[next]), m_points4dc[i]);
		float len = edge.length();
		if (len < minimum)
			minimum = len;
	}

	// Scale the image width by the display width.
	int rawWidth = m_image51c->m_imageSize.x;
	float width = (float)rawWidth;
	width = width * (float)TheDisplay->getWidth() / 1024.0f;
	if (width > minimum)
		width = minimum;

	BfmeVec2CY *prev = &m_points4dc[3];
	for (int i = 0; i < 4; i++)
	{
		int fallback = (i - 3);
		int next = (i + 1);
		if (next >= 4)
			next = fallback;
		BfmeVec2CY &point = m_points4dc[i];
		m_coords544[i] = point;
		m_coords564[i] = point;
		if (!point.IsExactlyEqualTo(m_points4dc[next]) && !point.IsExactlyEqualTo(*prev))
		{
			BfmeVec2CY firstVector;
			float first = wrapAngle(subtract0079CFF0(&firstVector, m_points4dc[next], point)->toAngle());
			BfmeVec2CY secondVector;
			float second = wrapAngle(subtract0079CFF0(&secondVector, *prev, point)->toAngle());

			float middle = wrapAngle(angleDifference(second, first) * 0.5f + first);
			float angle = angleDifference(middle, first);
			if (fabs(angle) > 0.00001f)
			{
				float distance = (width * 0.5f / (float)sin(angle));
				double bisector = middle;
				float offsetX = (float)cos(bisector) * distance;
				BfmeVec2CY offset;
				offset.y = ((float)sin(bisector) * distance);
				m_coords544[i].x += offsetX;
				m_coords544[i].y += offset.y;
				m_coords564[i].x -= offsetX;
				m_coords564[i].y -= offset.y;
			}
		}
		prev = &point;
	}

	m_coords524[0] = m_points4dc[0];
	m_coords524[1] = m_points4dc[1];
	m_coords524[2] = m_points4dc[2];
	m_coords524[3] = m_points4dc[3];
}
