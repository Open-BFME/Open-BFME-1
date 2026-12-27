// cl: /DNDEBUG /MD /EHsc
// Compiler-generated Render2DSentenceClass::PendingSurfaceStruct constructor.
// VectorClass<PendingSurfaceStruct> at 0x0093FEE0 constructs elements with this
// body. Unwind state 0 destroys this via ??1W3DRadarResetSurface@@QAE@XZ
// (0x008FC5B0), so that wrapper is the first base; Renderers is the
// DynamicVectorClass at +4.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??8?$VectorClass@PAD@@UBE_NABV0@@Z")() throw(...);
extern "C" void __identifier("?Resize@?$DynamicVectorClass@H@@UAE_NHPBH@Z")() throw(...);
extern "C" void __identifier("?Clear@?$DynamicVectorClass@PAVHAnimComboDataClass@@@@UAEXXZ")() throw(...);
extern "C" void __identifier("?ID@?$DynamicVectorClass@PAVVertexMaterialClass@@@@UAEHABQAVVertexMaterialClass@@@Z")() throw(...);
extern "C" void __identifier("?ID@?$VectorClass@PAVRender2DClass@@@@UAEHPBQAVRender2DClass@@@Z")() throw(...);

class W3DRadarResetSurface
{
public:
	W3DRadarResetSurface(void);
	~W3DRadarResetSurface(void);

	void *m_surface;
};

inline W3DRadarResetSurface::W3DRadarResetSurface(void)
	: m_surface(0)
{
}

class VectorClassDummy
{
public:
	BFME_TABLE_BASE
	VectorClassDummy(int size = 0, void *const *array = 0);
	virtual ~VectorClassDummy(void);
	virtual void vector1() = 0;
	virtual void vector2() = 0;
	virtual void vector3() = 0;
	virtual void vector4() = 0;
	virtual void vector5() = 0;

	void **Vector;
	int VectorMax;
	bool IsValid;
	bool IsAllocated;
	bool VectorClassPad[2];
};

inline VectorClassDummy::VectorClassDummy(int size, void *const *array) :
	Vector(0),
	VectorMax(size),
	IsValid(true),
	IsAllocated(false)
{
	(void)array;
	if (size) {
		if (array)
			Vector = (void **)array;
		else {
			Vector = new void *[size];
			IsAllocated = true;
		}
	}
}

class DynamicVectorDummy : public VectorClassDummy
{
public:
	BFME_TABLE_SLOT( vector1, VectorClassDummy, "??8?$VectorClass@PAD@@UBE_NABV0@@Z" )
	BFME_TABLE_SLOT( vector2, VectorClassDummy, "?Resize@?$DynamicVectorClass@H@@UAE_NHPBH@Z" )
	BFME_TABLE_SLOT( vector3, VectorClassDummy, "?Clear@?$DynamicVectorClass@PAVHAnimComboDataClass@@@@UAEXXZ" )
	BFME_TABLE_SLOT( vector4, VectorClassDummy, "?ID@?$DynamicVectorClass@PAVVertexMaterialClass@@@@UAEHABQAVVertexMaterialClass@@@Z" )
	BFME_TABLE_SLOT( vector5, VectorClassDummy, "?ID@?$VectorClass@PAVRender2DClass@@@@UAEHPBQAVRender2DClass@@@Z" )
	DynamicVectorDummy(int size = 0, void *const *array = 0);
	int ActiveCount;
	int GrowthStep;
};

inline DynamicVectorDummy::DynamicVectorDummy(int size, void *const *array)
	: VectorClassDummy(size, array)
{
	GrowthStep = 10;
	ActiveCount = 0;
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/render2dsentence.h
class Render2DSentenceClass
{
public:
	// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/render2dsentence.h
	struct PendingSurfaceStruct : public W3DRadarResetSurface
	{
		PendingSurfaceStruct(void);
		DynamicVectorDummy Renderers;
	};
};

Render2DSentenceClass::PendingSurfaceStruct::PendingSurfaceStruct(void)
{
}
