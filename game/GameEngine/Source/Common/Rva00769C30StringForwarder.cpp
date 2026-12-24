// cl: /Igame/Libraries/Source/WWVegas/WWLib
#include "ascii_string.h"

struct Rva00766AA0Buffer;
template <> inline bool StringBase<char>::isEmpty() const { return !m_data || m_data->length == 0; }

class BridgeInfo;
class PolygonTrigger;
class RenderObjClass;

// Defined in W3DScriptedModelDrawGetRamp.cpp (retail 0x00766AA0).
class W3DScriptedModelDraw
{
public:
	bool getRampRva00766AA0(BridgeInfo *info, AsciiString boneName,
		PolygonTrigger **polygon, RenderObjClass **mesh);
};

class Rva00769C30Interface
{
public:
	bool forwardString(Rva00766AA0Buffer *argument1, void **argument2, void **argument3);
};

// Retail 0x00769C30.  The receiver passed to the owner routine is the
// owner at interfaceThis - 0x0C; [this - 8] is the related object whose
// AsciiString is at +0xEC.
bool Rva00769C30Interface::forwardString(
	Rva00766AA0Buffer *argument1, void **argument2, void **argument3)
{
	void *interfaceThis = this;
	AsciiString local;
	const AsciiString *stringAt1FC = reinterpret_cast<const AsciiString *>(
		static_cast<char *>(interfaceThis) + 0x1FC);
	if (!stringAt1FC->isEmpty())
	{
		// Retail calls the matched StringBase<char> set at 0x00887C90
		// (`call 0xc87c90` at +0x0065), not an AsciiString-level setter.
		((StringBase<char> *)&local)->set(*stringAt1FC);
	}
	else
	{
		void *relatedObject = *reinterpret_cast<void **>(
			static_cast<char *>(interfaceThis) - 8);
		((StringBase<char> *)&local)->set(*reinterpret_cast<const AsciiString *>(
			static_cast<char *>(relatedObject) + 0xEC));
	}

	return reinterpret_cast<W3DScriptedModelDraw *>(
		static_cast<char *>(interfaceThis) - 0x0C)->getRampRva00766AA0(
			reinterpret_cast<BridgeInfo *>(argument1), local,
			reinterpret_cast<PolygonTrigger **>(argument2),
			reinterpret_cast<RenderObjClass **>(argument3));
}
