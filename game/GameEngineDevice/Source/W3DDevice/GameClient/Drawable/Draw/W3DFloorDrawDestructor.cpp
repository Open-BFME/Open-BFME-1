// cl: /DNDEBUG /MD /EHsc

template <typename T> struct StringInlineData
{
	int m_refCount;
	int m_length;
	T m_text[1];
};

#include "../../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"


class Rva006CCCA0Owner
{
public:
	void loadSchemeVariant( void *rawHandle, AsciiString name );
};

// Retail defines this global in BaseHeightMap.cpp as BaseHeightMapRenderObjClass *.
// The loadSchemeVariant call is reached through the TU-local view above.
class BaseHeightMapRenderObjClass;
extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;

// The tail call goes through ILT 0x0002CA0C to 0x00759350, the matched
// ??1W3DPropDraw@@MAE@XZ (ilt_oracle: exact), the base BFME2-Rebuild's
// W3DFloorDraw.h names too. Slot zero of W3DFloorDraw's table 0x00D22220 is
// its scalar deleting destructor 0x00751A40; no pure slot follows it.
class W3DPropDraw
{
protected:
	virtual ~W3DPropDraw();
};

class W3DFloorDraw : public W3DPropDraw
{
protected:
	virtual ~W3DFloorDraw();

private:
	const void *m_moduleData;
	void *m_drawable;
};

// ??1W3DFloorDraw@@MAE@XZ
W3DFloorDraw::~W3DFloorDraw()
{
	if ( m_moduleData )
	{
		void *drawable = m_drawable;
		if ( drawable )
		{
			reinterpret_cast<Rva006CCCA0Owner *>(TheTerrainRenderObject)->loadSchemeVariant(
				drawable,
				*(const AsciiString *)((const char *)m_moduleData + 8) );
		}
	}
}
