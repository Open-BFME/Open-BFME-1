// cl: /DNDEBUG /MD /EHsc

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/wwstring.h
// MSVC 7.1 folds `delete []` onto the scalar ??3@YAXPAX@Z unless the array
// form is declared where it can see it; retail calls ??_V@YAXPAX@Z here.
void operator delete[]( void *block );

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_G?$VectorClass@K@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??8?$VectorClass@VResolutionDescClass@@@@UBE_NABV0@@Z")() throw(...);
extern "C" void __identifier("?Resize@?$VectorClass@VResolutionDescClass@@@@UAE_NHPBVResolutionDescClass@@@Z")() throw(...);
extern "C" void __identifier("?Clear@?$VectorClass@E@@UAEXXZ")() throw(...);
extern "C" void __identifier("?ID@?$VectorClass@VResolutionDescClass@@@@UAEHABVResolutionDescClass@@@Z")() throw(...);
extern "C" void __identifier("?ID@?$DynamicVectorClass@VKeyClass@Curve3DClass@@@@UAEHPBVKeyClass@Curve3DClass@@@Z")() throw(...);

class StringClass
{
public:
	~StringClass();

private:
	char *m_data;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/rddesc.h
struct ResolutionDescClass
{
	int width;
	int height;
	int bitDepth;
	int refreshRate;
};

template <class T> class DynamicVectorClass
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( vector0, DynamicVectorClass, "??_G?$VectorClass@K@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( vector1, DynamicVectorClass, "??8?$VectorClass@VResolutionDescClass@@@@UBE_NABV0@@Z" )
	BFME_TABLE_SLOT( vector2, DynamicVectorClass, "?Resize@?$VectorClass@VResolutionDescClass@@@@UAE_NHPBVResolutionDescClass@@@Z" )
	BFME_TABLE_SLOT( vector3, DynamicVectorClass, "?Clear@?$VectorClass@E@@UAEXXZ" )
	BFME_TABLE_SLOT( vector4, DynamicVectorClass, "?ID@?$VectorClass@VResolutionDescClass@@@@UAEHABVResolutionDescClass@@@Z" )
	BFME_TABLE_SLOT( vector5, DynamicVectorClass, "?ID@?$DynamicVectorClass@VKeyClass@Curve3DClass@@@@UAEHPBVKeyClass@Curve3DClass@@@Z" )

	// The retail unwind states prove this cleanup cannot propagate an exception:
	// the first StringClass member reuses the vector's state instead of advancing it.
	~DynamicVectorClass() throw()
	{
		if (m_vector)
		{
			if (m_isAllocated)
			{
				delete[] m_vector;
				m_vector = 0;
			}
		}
		m_isAllocated = false;
		m_vectorMax = 0;
	}

private:
	T *m_vector;
	int m_vectorMax;
	bool m_isValid;
	bool m_isAllocated;
	char m_pad0E[2];
	int m_activeCount;
	int m_growthStep;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/rddesc.h
class RenderDeviceDescClass
{
public:
	~RenderDeviceDescClass();

private:
	StringClass m_deviceName;
	StringClass m_deviceVendor;
	StringClass m_devicePlatform;
	StringClass m_driverName;
	StringClass m_driverVendor;
	StringClass m_driverVersion;
	StringClass m_hardwareName;
	StringClass m_hardwareVendor;
	StringClass m_hardwareChipset;
	char m_capsAndAdapterIdentifier[0x57C];
	DynamicVectorClass<ResolutionDescClass> m_resolutions;
};

// ??1RenderDeviceDescClass@@QAE@XZ
RenderDeviceDescClass::~RenderDeviceDescClass()
{
}
