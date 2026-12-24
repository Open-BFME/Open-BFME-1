// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad
// stlport
// 0x006E0580, 3400 bytes: W3DView::buildCameraTransform's camera state body
// (called at 0x00741D30+0x485). From the view's position, zoom, angle and pitch it
// computes the camera source and target, applies the pitch effect, the camera
// lock and the shaker, follows a slave bone and writes the transform.

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include <new>
#define _OPERATOR_NEW_DEFINED_
#include <math.h>
#include "../../../../Libraries/Source/WWVegas/WWMath/vector3.h"
#include "../../../../Libraries/Source/WWVegas/WWMath/matrix3d.h"

class Object;
#define BFME_GAMELOGIC_LOOKUP_VISIBLE
#include "../../../../GameEngine/Source/Common/Thing/GameLogicObjectLookup.h"
enum KindOfType
{
	KINDOF_12 = 12
};
class Thing
{
public:
	bool isKindOf(KindOfType) const;
};
class Drawable
{
public:
	void **getDrawModules();
};
#define V1(p) virtual void p() = 0;
#define V10(p) V1(p##0) V1(p##1) V1(p##2) V1(p##3) V1(p##4) V1(p##5) V1(p##6) V1(p##7) V1(p##8) V1(p##9)
class Object
{
public:
	V10(a)
	virtual Drawable *getDrawable() const = 0;
	const Coord3D *getPosition() const { return &m_pos; }
	char pad04[0x34];
	Coord3D m_pos;
};
class ObjectDrawInterface
{
public:
	V1(a0)
	V1(a1) virtual bool boneTransform(const AsciiString &, Matrix3D *) const = 0;
};
class DrawModule
{
public:
	V10(a)
	V10(b) V10(c) V1(d0) V1(d1) V1(d2) V1(d3) V1(d4) V1(d5) V1(d6) V1(d7) V1(d8) virtual ObjectDrawInterface *getObjectDrawInterface() = 0;
};
class ScriptEngine
{
public:
	V10(a)
	V10(b) V1(c0) V1(c1) V1(c2) V1(c3) V1(c4) V1(c5) V1(c6) virtual Object *getUnitNamed(AsciiString name) = 0;
};
class Display
{
public:
	V10(a)
	V10(b) V10(c) V10(d) V10(e) V10(f) V10(g) V1(h0) V1(h1) V1(h2) V1(h3) V1(h4) V1(h5) V1(h6) V1(h7) virtual bool isLetterBoxed() = 0;
};
extern GameLogic *TheGameLogic;
extern ScriptEngine *TheScriptEngine;
extern Display *TheDisplay;
class CameraShakeSystemClass
{
public:
	void Timestep(float);
	void Update_Camera_Shaker(Vector3, Vector3 *);
};
extern CameraShakeSystemClass CameraShakerSystem;
struct Rva006E0080Context;
class Rva006E0080Owner
{
public:
	void step006E0080(Vector3 *, Vector3 *, Rva006E0080Context *);
};
static __forceinline float maxf(float a, float b) { return a > b ? a : b; }
static __forceinline float minf(float a, float b) { return a < b ? a : b; }
class Gen_006DFC60
{
public:
	Matrix3D *transform;
	float distance;
	Vector3 source;
	Vector3 target;
	Vector3 shakerAngles;
	float groundLevel, zoom, angle, pitch, roll, fov, finalAngle, targetZ;
	Coord3D pos, previousPos;
	Vector3 direction;
	float accelX, accelY;
	bool clamp;
	char p79[3];
	float minX, minY, maxX, maxY;
	bool realZoom;
	char p8d[3];
	Vector3 offset;
	bool live;
	char p9d[3];
	float fxPitch;
	int lock;
	bool hold, retain, slaved;
	char pab;
	AsciiString slaveName, boneName;
	char pb4[0x1c];
	bool special, pd1, nearAdjust, pd3;
	int mode;
};

// Rotation about an axis (Matrix3D::Set(axis, angle)). Retail inlines it for
// the Z axis and the X axis with a different grouping of the products.
class RotationMatrix3D : public Matrix3D
{
public:
	RotationMatrix3D() {}

	__forceinline void setPitch(const Vector3 &axis, double angle)
	{
		float c = cosf(angle);
		float s = (float)sin(angle);
		float t = 1.0f - c;

		Row[0].Set((float)(axis.X * axis.X + c * (1 - axis.X * axis.X)), (float)(axis.X * axis.Y * t - axis.Z * s), (float)(axis.Z * axis.X * t + axis.Y * s), 0.0f);
		Row[1].Set((float)(axis.X * axis.Y * t + axis.Z * s), (float)(axis.Y * axis.Y + c * (1 - axis.Y * axis.Y)), (float)((float)(axis.Y * axis.Z) * (1.0f - c) - axis.X * s), 0.0f);
		Row[2].Set((float)(axis.Z * axis.X * t - axis.Y * s), (float)((float)(axis.Y * axis.Z) * (1.0f - c) + axis.X * s), (float)(axis.Z * axis.Z + c * (1 - axis.Z * axis.Z)), 0.0f);
	}

	__forceinline void setAngle(const Vector3 &axis, float angle)
	{
		float c = cosf(angle);
		float s = sinf(angle);

		Row[0].Set((float)(axis.X * axis.X + c * (1 - axis.X * axis.X)), (float)((float)(axis.X * (axis.Y * (1.0f - c))) - axis.Z * s), (float)(axis.Z * (axis.X * (1.0f - c)) + axis.Y * s), 0.0f);
		Row[1].Set((float)((float)(axis.X * (axis.Y * (1.0f - c))) + axis.Z * s), (float)(axis.Y * axis.Y + c * (1 - axis.Y * axis.Y)), (float)(axis.Y * axis.Z * (1.0f - c) - axis.X * s), 0.0f);
		Row[2].Set((float)(axis.Z * (axis.X * (1.0f - c)) - axis.Y * s), (float)(axis.Y * axis.Z * (1.0f - c) + axis.X * s), (float)(axis.Z * axis.Z + (float)(c * (1 - axis.Z * axis.Z))), 0.0f);
	}
};

// Matrix3D::Rotate_Y for the final angle. The sine and cosine sit in a Vector2
// and one product is rounded to float first, as retail orders the products.
static __forceinline void rotateY(Matrix3D &m, float theta)
{
	Vector2 r(sinf(theta), 0.0f);
	r.Y = cosf(theta);
	float x, z;
	x = m[0][0];
	z = m[0][2];
	m[0][0] = (float)(r.Y * x - r.X * z);
	m[0][2] = (float)(r.X * x + (float)(r.Y * z));
	x = m[1][0];
	z = m[1][2];
	m[1][0] = (float)(r.Y * x - r.X * z);
	m[1][2] = (float)(r.X * x + (float)(r.Y * z));
	x = m[2][0];
	z = m[2][2];
	m[2][0] = (float)(r.Y * x - r.X * z);
	m[2][2] = (float)(r.X * x + (float)(r.Y * z));
}
class Rva006E0580State
{
public:
	void build(Gen_006DFC60 *s);
	char pad00[0x10];
	Vector3 previousSource;
	char pad1C[2];
	bool flag1E;
};
void Rva006E0580State::build(Gen_006DFC60 *s)
{

	Vector3 src, tgt;
	s->pos.x += s->accelX;
	s->pos.y += s->accelY;
	if (s->mode == 2)
	{
		src = *(Vector3 *)&s->pos;
		if (s->direction.Length2() == 0.0f)
		{
			tgt = src;
			tgt.Z = 0.0f;
		}
		else
		{
			tgt = s->direction;
		}
		s->transform->Make_Identity();
		s->transform->Look_At(src, tgt, s->roll);
		return;
	}
	if (s->clamp)
	{
		s->pos.x = maxf(s->minX, s->pos.x);
		s->pos.x = minf(s->maxX, s->pos.x);
		s->pos.y = maxf(s->minY, s->pos.y);
		s->pos.y = minf(s->maxY, s->pos.y);
	}
	bool useRealZoomCam = s->realZoom;
	if (useRealZoomCam)
	{
		src = s->offset;
		float capped = s->zoom;
		if (capped > 1.0f)
			capped = 1.0f;
		if (capped < 0.5f)
			capped = 0.5f;
		s->fov = 0.87266463f * capped;
	}
	else
	{
		src.X = s->offset.X * s->zoom;
		src.Y = s->offset.Y * s->zoom;
		src.Z = s->offset.Z * s->zoom;
		if (s->live)
		{
			Object *object = TheGameLogic->findObjectByID(s->lock);
			if (object)
				src.Z = (s->offset.Z + object->getPosition()->z) * s->zoom;
		}
	}
	tgt.Set(0, 0, 0);
	{
		float factor = 1.0 - (float)(s->groundLevel / src.Z);
		RotationMatrix3D angleTransform;
		angleTransform.setAngle(Vector3(0.0f, 0.0f, 1.0f), s->angle);
		RotationMatrix3D pitchTransform;
		pitchTransform.setPitch(Vector3(1.0f, 0.0f, 0.0f), s->pitch);
		pitchTransform.mulVector3(src);
		angleTransform.mulVector3(src);
		src *= factor;
	}
	src.X += s->pos.x;
	src.Y += s->pos.y;
	tgt.X += s->pos.x;
	tgt.Y += s->pos.y;
	Object *object = s->live ? TheGameLogic->findObjectByID(s->lock) : 0;
	if (s->live && (!object || ((Thing *)object)->isKindOf(KINDOF_12)))
	{
		RotationMatrix3D angleTransform;
		angleTransform.setAngle(Vector3(0.0f, 0.0f, 1.0f), s->angle);
		RotationMatrix3D pitchTransform;
		pitchTransform.setPitch(Vector3(1.0f, 0.0f, 0.0f), s->pitch);
		pitchTransform.mulVector3(src);
		angleTransform.mulVector3(src);
		src.X += s->pos.x;
		src.Y += s->pos.y;
		src.Z += s->pos.z;
		tgt.X += s->pos.x;
		tgt.Y += s->pos.y;
		tgt.Z = s->pos.z + s->targetZ;
	}
	else
	{
		src.Z += s->groundLevel;
		tgt.Z = s->groundLevel + s->targetZ;
	}
	if (useRealZoomCam)
	{
		float pitch_adjust = 1.0f;
		if (!TheDisplay->isLetterBoxed())
		{
			float capped = s->zoom;
			if (capped > 1.0f)
				capped = 1.0f;
			if (capped < 0.5f)
				capped = 0.5f;
			src.Z *= capped * 0.75f + 0.25f;
			pitch_adjust = capped;
		}
		s->fxPitch = (0.25f + pitch_adjust * 0.75f);
		{
			float k = 1.0f / s->fxPitch;
			src.X = (src.X - tgt.X) * k + tgt.X;
			src.Y = (src.Y - tgt.Y) * k + tgt.Y;
		}
	}
	else if (!(s->fxPitch <= 1.0f || s->live))
	{
		float k = 1.0f / s->fxPitch;
		src.X = (src.X - tgt.X) * k + tgt.X;
		src.Y = (src.Y - tgt.Y) * k + tgt.Y;
	}
	else if (s->live)
	{
		if (flag1E)
			flag1E = false;
		previousSource = src;
		Vector3 a = tgt;
		a.Z = 0;
		Vector3 b = src;
		b.Z = 0;
		float distance = Vector3::Distance(a, b);
		float height = tanf(s->fxPitch) * distance;
		tgt.Z = src.Z - height;
	}
	else
	{
		float height = src.Z - tgt.Z;
		height *= s->fxPitch;
		tgt.Z = src.Z - height;
	}
	if (s->hold)
	{
		Vector3 delta = s->source - src;
		src = s->source;
		tgt += delta;
		s->pos = s->previousPos;
		s->pos.x += delta.X;
		s->pos.y += delta.Y;
		s->previousPos = s->pos;
		if (!s->retain)
			s->hold = false;
	}
	s->source = src;
	s->target = tgt;
	{
		Vector3 d = s->source;
		d -= s->target;
		s->distance = WWMath::Sqrt(d.X * d.X + d.Y * d.Y + d.Z * d.Z);
	}
	if (!s->special)
		((Rva006E0080Owner *)this)->step006E0080(&src, &tgt, (Rva006E0080Context *)s);
	if (s->direction.Length2() > 0.0f)
		tgt.Set(s->direction.X, s->direction.Y, s->direction.Z);
	s->transform->Make_Identity();
	s->transform->Look_At(src, tgt, s->roll);
	if (!s->special)
	{
		(*(CameraShakeSystemClass **)&CameraShakerSystem)->Timestep(1.0f / 30.0f);
		(*(CameraShakeSystemClass **)&CameraShakerSystem)->Update_Camera_Shaker(src, &s->shakerAngles);
		s->transform->Rotate_X(s->shakerAngles.X);
		s->transform->Rotate_Y(s->shakerAngles.Y);
		s->transform->Rotate_Z(s->shakerAngles.Z);
	}
	if (s->slaved)
	{
		Object *slave = TheScriptEngine->getUnitNamed(s->slaveName);
		if (slave)
		{
			Drawable *drawable = slave->getDrawable();
			if (drawable)
			{
				for (DrawModule **m = (DrawModule **)drawable->getDrawModules(); *m; ++m)
				{
					const ObjectDrawInterface *di = (*m)->getObjectDrawInterface();
					if (di)
					{
						Matrix3D tm(false);
						di->boneTransform(s->boneName, &tm);
						*s->transform = tm;
						Vector3 p = s->transform->Get_Translation();
						s->previousPos.x = p.X;
						s->previousPos.y = p.Y;
						s->previousPos.z = p.Z;
						break;
					}
				}
			}
			else
				s->slaved = false;
		}
		else
			s->slaved = false;
	}
	rotateY(*s->transform, s->finalAngle);
	if (s->special && s->nearAdjust)
	{
		src.X = tgt.X + (src.X - tgt.X) / (90.0f + s->fxPitch);
		src.Y = tgt.Y + (src.Y - tgt.Y) / (90.0f + s->fxPitch);
		s->transform->Look_At(src, tgt, 0.0f);
		s->source = src;
		s->target = tgt;
	}
}
