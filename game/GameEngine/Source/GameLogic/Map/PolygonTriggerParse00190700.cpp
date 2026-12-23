// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// ?guard@Rva00190700Guard@@QAE_NPAX0@Z
// Retail 0x00190700 (1438 bytes), called by 0x00190F10 through ILT 0x00013B10.
// The reading half of Zero Hour's PolygonTrigger::ParsePolygonTriggersDataChunk
// (GameLogic/Map/PolygonTrigger.cpp): reads every polygon trigger of the chunk and
// links it to the owner's list. Version 5 of the chunk adds the water settings
// (six textures, color, additive flag, two scales and the transparency); older
// chunks take them from TheWaterTransparency. BFME 2 has the per-trigger half at
// 0x00328E96 (open-bfme-2, Common/Rva00328E96WaterRecord.cpp).
#include "ascii_string.h"

class DataChunkInput
{
public:
	AsciiString readAsciiString();
	int readInt();
	char readByte();
	float readReal();
};

struct DataChunkInfo
{
	char m_pad00[8];
	unsigned short m_version;
};

struct RGBColor
{
	float red, green, blue;

	void setFromInt(int c)
	{
		red = ((c >> 16) & 0xff) / 255.0f;
		green = ((c >> 8) & 0xff) / 255.0f;
		blue = (c & 0xff) / 255.0f;
	}
};

struct BfmeVector3BG
{
	int x;
	int y;
	int z;
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;
};

class WaterTransparencySetting
{
public:
	const WaterTransparencySetting *getFinalOverride() const
	{
		if (m_override)
			return (const WaterTransparencySetting *)m_override->getFinalOverride();
		return this;
	}

	void *m_vtable;
	Overridable *m_override;
	char m_pad08[0x14 - 8];
	RGBColor m_color;
	char m_pad20[0x2c - 0x20];
	bool m_additive;
	char m_pad2d[3];
	AsciiString m_standingWaterTexture;
	float m_transparency;
};

template<class T> class OVERRIDE
{
public:
	const T *get() const
	{
		if (!m_pointer)
			return 0;
		return m_pointer->getFinalOverride();
	}
	operator const T *() const { return get(); }
	const T *operator->() const { return get(); }

	T *m_pointer;
};
extern OVERRIDE<WaterTransparencySetting> TheWaterTransparency;

extern int TheBfmeDrawableDirtyFlags;

class BfmeElemBX
{
public:
	BfmeElemBX();
	~BfmeElemBX();

	AsciiString &str() { return *(AsciiString *)this; }
private:
	char m_body[4];
};

class BfmeOwnVVB;
class BfmeOwnVVBNodeList
{
public:
	BfmeOwnVVBNodeList() : m_nodes(0) {}
	BfmeOwnVVB *m_nodes;
};

class Gen_0018F210
{
public:
	void bfmeGrowVector3();
	void append(const BfmeVector3BG &value)
	{
		if (m_count == m_capacity)
			bfmeGrowVector3();
		TheBfmeDrawableDirtyFlags |= 1;
		m_values[m_count] = value;
		++m_count;
		m_valuesDirty = true;
	}

private:
	char m_head[0x10];
	BfmeVector3BG *m_values;
	int m_count;
	int m_capacity;
	char m_gap[0x14];
	bool m_valuesDirty;
};

class BfmeOwnVVB : public BfmeOwnVVBNodeList
{
public:
	BfmeOwnVVB(int id, void *arg);
	virtual void *destroy(unsigned int flags);

	void setTriggerName(const AsciiString &name) { m_name = name; }
	void setLayerName(const AsciiString &name) { m_layerName = name; }
	void setTexture(AsciiString value, unsigned int index)
	{
		if (index < 6)
		{
			TheBfmeDrawableDirtyFlags |= 1;
			m_textures[index] = value;
		}
	}
	void setColor(const RGBColor &color) { TheBfmeDrawableDirtyFlags |= 1; m_color = color; }
	void setAdditive(bool additive) { TheBfmeDrawableDirtyFlags |= 1; m_additive = additive; }
	void setScaleA(float v) { TheBfmeDrawableDirtyFlags |= 1; m_scaleA = v; }
	void setScaleB(float v) { TheBfmeDrawableDirtyFlags |= 1; m_scaleB = v; }
	void setTransparency(float v) { TheBfmeDrawableDirtyFlags |= 1; m_transparency = v; }
	void setWaterArea(bool v) { TheBfmeDrawableDirtyFlags |= 1; m_water = v; }
	void setRiver(bool v) { TheBfmeDrawableDirtyFlags |= 1; m_river = v; }
	void setRiverStart(int v) { TheBfmeDrawableDirtyFlags |= 1; m_riverStart = v; }
	void addPoint(const BfmeVector3BG &value) { ((Gen_0018F210 *)this)->append(value); }

	AsciiString m_name;
	int m_id;
	BfmeVector3BG *m_values;
	int m_count;
	int m_capacity;
	char m_pad1c[0x32 - 0x1c];
	bool m_water;
	char m_pad33;
	AsciiString m_layerName;
	char m_pad38[8];
	bool m_river;
	int m_riverStart;
	AsciiString m_textures[6];
	bool m_additive;
	RGBColor m_color;
	float m_scaleA;
	float m_scaleB;
	char m_pad78[4];
	float m_transparency;
	char m_pad80[8];
};

class Rva00190700Guard
{
public:
	bool guard(void *file, void *info);

private:
	char m_pad00[0xc];
	BfmeOwnVVB **m_tail;
};

bool Rva00190700Guard::guard(void *fileArg, void *infoArg)
{
	DataChunkInput &file = *(DataChunkInput *)fileArg;
	DataChunkInfo *info = (DataChunkInfo *)infoArg;
	int count;
	int numPoints;
	int triggerID;
	int maxTriggerId = 0;
	bool isWater;
	bool isRiver;
	int riverStart;
	AsciiString triggerName;
	AsciiString layerName;
	BfmeVector3BG loc;
	count = file.readInt();
	AsciiString textures[6];
	OVERRIDE<WaterTransparencySetting> water = TheWaterTransparency;
	float transparency = water->m_transparency;
	bool additive = water->m_additive;
	RGBColor color = water->m_color;
	// One step above 0.06f, as in the trigger constructor at 0x001901F0.
	float scaleA = 0.060000002f;
	float scaleB = 0.060000002f;
	while (count > 0)
	{
		count--;
		triggerName = file.readAsciiString();
		if (info->m_version >= 4)
			layerName = file.readAsciiString();
		triggerID = file.readInt();
		isWater = false;
		if (info->m_version >= 2)
			isWater = file.readByte() != 0;
		isRiver = false;
		riverStart = 0;
		if (info->m_version >= 3)
		{
			isRiver = file.readByte() != 0;
			riverStart = file.readInt();
		}
		if (info->m_version >= 5)
		{
			for (int i = 0; i < 6; ++i)
				textures[i] = file.readAsciiString();
			additive = file.readByte() != 0;
			color.setFromInt(file.readInt());
			scaleA = file.readReal();
			scaleB = file.readReal();
			transparency = file.readReal();
		}
		else
		{
			textures[0] = TheWaterTransparency->m_standingWaterTexture;
			textures[1].StringBase<char>::set("Noise0000.tga", 13);
			textures[2].StringBase<char>::set("TWAlphaEdge.tga", 15);
			textures[3].StringBase<char>::set("WaterSurfaceBubbles.tga", 23);
			textures[4].StringBase<char>::set("WaterRippleBump.tga", 19);
			textures[5].StringBase<char>::set("SkyEnv.tga", 10);
		}

		numPoints = file.readInt();
		BfmeOwnVVB *trigger = new BfmeOwnVVB(triggerID, (void *)(numPoints + 1));
		if (isWater)
		{
			for (int i = 0; i < 6; ++i)
				trigger->setTexture(textures[i], i);
			trigger->setColor(color);
			trigger->setAdditive(additive);
			trigger->setScaleA(scaleA);
			trigger->setScaleB(scaleB);
			trigger->setTransparency(transparency);
		}
		trigger->setTriggerName(triggerName);
		if (info->m_version >= 4)
			trigger->setLayerName(layerName);
		trigger->setWaterArea(isWater);
		trigger->setRiver(isRiver);
		trigger->setRiverStart(riverStart);
		if (triggerID > maxTriggerId)
			maxTriggerId = triggerID;
		for (int i = 0; i < numPoints; i++)
		{
			loc.x = file.readInt();
			loc.y = file.readInt();
			loc.z = file.readInt();
			trigger->addPoint(loc);
		}
		if (numPoints < 2)
		{
			trigger->destroy(1);
			continue;
		}
		BfmeOwnVVB **tail = m_tail;
		*tail = trigger;
		m_tail = &trigger->m_nodes;
	}
	return true;
}
