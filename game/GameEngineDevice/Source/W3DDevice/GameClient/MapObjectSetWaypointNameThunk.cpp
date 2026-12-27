// cl: /DNDEBUG /MD /GX- /O2 /Ob2
// readable body of ?setWaypointName@MapObject@@QAEXVAsciiString@@@Z: game/GameEngineDevice/Source/W3DDevice/GameClient/WorldHeightMap.cpp

// Open-BFME5: MapObject::setWaypointName
// Retail: Dict global setAsciiString(name) then assign result into this+0x24.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString
{
public:
	unsigned int m_data;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Dict.h
class Dict
{
public:
	AsciiString *setAsciiString(AsciiString name);
};

extern "C" Dict __identifier("?TheKey_waypointName@@3VStaticNameKey@@B");
#define g_theWaypointNameDict __identifier("?TheKey_waypointName@@3VStaticNameKey@@B")

class AsciiStringField
{
public:
	void set(AsciiString *src);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/MapObject.h
class MapObject
{
public:
	void setWaypointName(AsciiString name);

private:
	char m_pad[0x24];
	AsciiStringField m_name;
};

// ?setWaypointName@MapObject@@QAEXVAsciiString@@@Z
void MapObject::setWaypointName(AsciiString name)
{
	AsciiString *result = g_theWaypointNameDict.setAsciiString(name);
	m_name.set(result);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?set@AsciiStringField@@QAEXPAVAsciiString@@@Z=?setAsciiString@Dict@@QAEXW4NameKeyType@@ABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?setAsciiString@Dict@@QAEPAVAsciiString@@V2@@Z=?key@StaticNameKey@@QBE?AW4NameKeyType@@XZ")
