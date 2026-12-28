// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas
// W3DLightDraw::reactToTransformChange, retail RVA 0x00758AC0.

#include "../../../../../../Libraries/Include/Lib/Coord3D.h"

#include "matrix3d.h"

struct BfmeAsciiStringData
{
	int references;
	unsigned short length;
	unsigned short capacity;
	char text[1];
};

class AsciiString
{
public:
	BfmeAsciiStringData *data;

	__forceinline const char *str() const
	{
		return data ? data->text : "";
	}
};

// AsciiString::isEmpty, expanded in place.  An inline member would emit a
// ?isEmpty@AsciiString@@QBE_NXZ COMDAT that is not retail's body (retail
// routes that name through ILT 0x0005E4C0 to StringBase<char>::isEmpty).
static __forceinline bool asciiIsEmpty( const AsciiString &string )
{
	return string.data == 0 || string.data->length == 0;
}

class W3DLightDrawModuleData
{
private:
	char padding[0x44];

public:
	AsciiString boneName;
};

class Drawable
{
public:
	const Matrix3D *getTransformMatrix() const;
};

// Retail routes this bone-position query through the incremental-link thunk
// at 0x0003EC11, whose body is Drawable::getCurrentWorldspaceClientBonePositions.
extern "C" void __identifier("?getCurrentWorldspaceClientBonePositions@Drawable@@QBE_NPBDAAVMatrix3D@@@Z")() throw(...);

class W3DDynamicLight
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4C();
	virtual void slot50();
	virtual void Set_Transform(const Matrix3D &transform);
};

class W3DLightDraw
{
public:
	virtual void reactToTransformChange(const Matrix3D *oldMtx,
		const Coord3D *oldPos, float oldAngle);

	W3DLightDrawModuleData *m_moduleData;
	Drawable *m_drawable;
	W3DDynamicLight *m_light;
};

void W3DLightDraw::reactToTransformChange(const Matrix3D *, const Coord3D *, float)
{
	if (m_light)
	{
		Matrix3D transform = *m_drawable->getTransformMatrix();
		if (!asciiIsEmpty(m_moduleData->boneName))
		{
			Matrix3D boneTransform;
			const char *boneName = m_moduleData->boneName.str();
			Drawable *draw = m_drawable;
			typedef bool (Drawable::*Fn)(const char *, Matrix3D &) const;
			union { void (*fn)(); Fn call; } u = { __identifier("?getCurrentWorldspaceClientBonePositions@Drawable@@QBE_NPBDAAVMatrix3D@@@Z") };
			if ((draw->*u.call)(boneName, boneTransform))
				transform = boneTransform;
		}
		m_light->Set_Transform(transform);
	}
}
