// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// stlport

// Retail 0x0013C720, 1344 bytes: writes one line per draw module condition state and per
// transition animation of every thing template to a statistics file.
// The BFME 2 counterpart is 0x0050CBA2 (Open-BFME-2, Rva0050CBA2StatsDump.cpp).

#include <vector>
#include "ascii_string.h"

// Retail closes the file through the CRT import.
extern "C" __declspec(dllimport) int __cdecl fclose(void *stream);

class Rva0013A820;

// The 0x48-byte statistics record; its destructor is matched at 0x0013A8E0.
class Open2Dtor13A8E0
{
public:
	Open2Dtor13A8E0() {}
	~Open2Dtor13A8E0();

	__forceinline void reset()
	{
		m_00.StringBase<char>::clear();
		m_04.StringBase<char>::clear();
		m_08.StringBase<char>::clear();
		m_0C.StringBase<char>::clear();
		m_model.StringBase<char>::clear();
		m_1C.StringBase<char>::clear();
		m_animation.StringBase<char>::clear();
		m_28.StringBase<char>::clear();
		m_3C.StringBase<char>::clear();
		m_44.StringBase<char>::clear();
		m_40 = 0;
		m_38 = 0;
		m_34 = 0;
		m_30 = 0;
		m_2C = 0;
		m_frames = 0;
		m_polys = 0;
		m_verts = 0;
	}

	AsciiString m_00;
	AsciiString m_04;
	AsciiString m_08;
	AsciiString m_0C;
	AsciiString m_model;
	int m_verts;
	int m_polys;
	AsciiString m_1C;
	AsciiString m_animation;
	int m_frames;
	AsciiString m_28;
	int m_2C;
	int m_30;
	int m_34;
	int m_38;
	AsciiString m_3C;
	int m_40;
	AsciiString m_44;
};

class BfmeD1191 : public Open2Dtor13A8E0
{
public:
	BfmeD1191(const char *filename);
	~BfmeD1191() { fclose(m_bfme48); }
	void bfmeDump1191(void);

	char *m_bfme48;
};

class Rva0013A0C0
{
public:
	void operator=(const Rva0013A0C0 &other);
};

class Rva0013A1A0
{
public:
	void copyTo(Rva0013A1A0 &dest) const;
};

class Rva0013B2F0StringTable;
class Rva0013B990Template;

// Condition state element, 0x128 bytes.
class Gen_007622C0
{
public:
	unsigned char m_unreconstructed_00[0x128];
};

// Animation entry of a transition, 0x38 bytes; the name is at +0x08.
struct Rva0013C720Animation
{
	const AsciiString &getName() const { return m_name; }

	unsigned char m_unreconstructed_00[8];
	AsciiString m_name;
	unsigned char m_unreconstructed_0C[0x2C];
};

// Transition state element, 0xBC bytes.
struct Rva0013C720Transition
{
	unsigned char m_unreconstructed_00[0x2C];
	Rva0013C720Animation *m_animationBegin;
	Rva0013C720Animation *m_animationEnd;
	unsigned char m_unreconstructed_34[0x88];
};

// The module data's two element vectors, under the names their destructors are pinned with.
class Rva0077CDE0Opaque2
{
public:
	Rva0077CDE0Opaque2(const Rva0077CDE0Opaque2 &that);
	~Rva0077CDE0Opaque2();

	Gen_007622C0 *m_begin;
	Gen_007622C0 *m_end;
	Gen_007622C0 *m_endOfStorage;
};

class Rva0077CDE0Vec3
{
public:
	Rva0077CDE0Vec3(const Rva0077CDE0Vec3 &that);
	~Rva0077CDE0Vec3();

	Rva0013C720Transition *m_begin;
	Rva0013C720Transition *m_end;
	Rva0013C720Transition *m_endOfStorage;
};

class W3DModelDrawModuleData
{
public:
	unsigned char m_unreconstructed_00[0x18];
	Rva0077CDE0Opaque2 m_conditionStates;
	Rva0077CDE0Vec3 m_transitionStates;
};

class ModuleData
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual const W3DModelDrawModuleData *getAsW3DModelDrawModuleData() const;
};

class ModuleInfo
{
	struct Nugget
	{
		AsciiString first;
		AsciiString m_moduleTag;
		const ModuleData *second;
		int interfaceMask;
		bool copiedFromDefault;
		bool inheritable;
	};
	_STL::vector<Nugget> m_info;

public:
	int getCount() const { return m_info.size(); }
	const ModuleData *getNthData(int i) const
	{
		if (i >= 0 && i < m_info.size())
		{
			return m_info[i].second;
		}
		return 0;
	}
};

class ThingTemplate
{
public:
	unsigned char m_unreconstructed_000[0x2A0];
	ModuleInfo m_drawModuleInfo;
	unsigned char m_unreconstructed_2AC[0x38C - 0x2AC];
	ThingTemplate *m_nextThingTemplate;
};

class ThingFactory
{
public:
	virtual void slot00();
	ThingTemplate *firstTemplate() { return m_firstTemplate; }

	int m_unreconstructed_04;
	ThingTemplate *m_firstTemplate;
};
extern ThingFactory *TheThingFactory;

class RenderObjClass
{
public:
	virtual void Delete_This();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual int Get_Num_Polys() const;
	virtual int Get_Num_Verts() const;

	void Release_Ref()
	{
		if (--m_numRefs == 0)
			Delete_This();
	}

	int m_numRefs;
};

class HAnimClass
{
public:
	virtual void Delete_This();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual int Get_Num_Frames();

	void Release_Ref()
	{
		if (--m_numRefs == 0)
			Delete_This();
	}

	int m_numRefs;
};

RenderObjClass *Create_Render_Obj(const char *name);
HAnimClass *Get_HAnim(const char *name);

class Rva0013C720Owner
{
public:
	bool build(Rva0013A820 *out, const Rva0013B2F0StringTable *moduleInfo, const Rva0013B990Template *source,
	           const Gen_007622C0 *entry, int index);
	bool rva0013BE40(Rva0013A820 *out, int index);
	bool dump(const char *filename);
};

bool Rva0013C720Owner::dump(const char *filename)
{
	BfmeD1191 record(filename);
	float count = 0.0f;
	ThingTemplate *thing;
	for (thing = TheThingFactory->firstTemplate(); thing; thing = thing->m_nextThingTemplate)
		count += 1.0f;
	for (thing = TheThingFactory->firstTemplate(); thing && count > 0.0f; thing = thing->m_nextThingTemplate)
	{
		ModuleInfo *modules = &thing->m_drawModuleInfo;
		int moduleCount = modules->getCount();
		for (int i = 0; i < moduleCount; ++i)
		{
			const ModuleData *data = modules->getNthData(i);
			if (!data)
				continue;
			const W3DModelDrawModuleData *asset = data->getAsW3DModelDrawModuleData();
			if (!asset)
				continue;
			Rva0077CDE0Opaque2 states(asset->m_conditionStates);
			Rva0077CDE0Vec3 transitions(asset->m_transitionStates);
			Open2Dtor13A8E0 saved;
			for (Gen_007622C0 *state = states.m_begin; state != states.m_end; ++state)
			{
				if (!build(reinterpret_cast<Rva0013A820 *>(static_cast<Open2Dtor13A8E0 *>(&record)),
				           reinterpret_cast<const Rva0013B2F0StringTable *>(modules),
				           reinterpret_cast<const Rva0013B990Template *>(thing), state, i))
				{
					record.reset();
					continue;
				}
				RenderObjClass *robj = Create_Render_Obj(record.m_model.str());
				if (robj)
				{
					record.m_polys = robj->Get_Num_Polys();
					record.m_verts = robj->Get_Num_Verts();
					rva0013BE40(reinterpret_cast<Rva0013A820 *>(static_cast<Open2Dtor13A8E0 *>(&record)), i);
					robj->Release_Ref();
				}
				reinterpret_cast<const Rva0013A1A0 &>(record).copyTo(reinterpret_cast<Rva0013A1A0 &>(saved));
				record.bfmeDump1191();
				record.reset();
			}
			reinterpret_cast<Rva0013A0C0 &>(record) = reinterpret_cast<const Rva0013A0C0 &>(saved);
			AsciiString previous;
			for (Rva0013C720Transition *transition = transitions.m_begin; transition != transitions.m_end;
			     ++transition)
			{
				for (Rva0013C720Animation *anim = transition->m_animationBegin;
				     anim != transition->m_animationEnd; ++anim)
				{
					if (anim->getName().compare(previous) == 0)
						continue;
					record.m_animation = anim->getName();
					previous = anim->getName();
					HAnimClass *hanim = Get_HAnim(anim->getName().str());
					if (hanim)
					{
						record.m_frames = hanim->Get_Num_Frames();
						hanim->Release_Ref();
					}
					record.bfmeDump1191();
				}
			}
			record.reset();
		}
	}
	return true;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??1Rva0077CDE0Opaque2@@QAE@XZ=??1?$vector@UGen0002306F@@V?$allocator@UGen0002306F@@@_STL@@@_STL@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1Rva0077CDE0Vec3@@QAE@XZ=??1?$vector@UGen0004A1C4@@V?$allocator@UGen0004A1C4@@@_STL@@@_STL@@QAE@XZ")
#pragma comment(linker, "/alternatename:??0Rva0077CDE0Vec3@@QAE@ABV0@@Z=??0?$vector@URva0077CC10Element@@V?$allocator@URva0077CC10Element@@@_STL@@@_STL@@QAE@ABV01@@Z")
#pragma comment(linker, "/alternatename:??0Rva0077CDE0Opaque2@@QAE@ABV0@@Z=??0?$vector@U?$pair@$$CBUGen_t_0013a700_k4@@UGen_t_0013a700_p12cd@@@_STL@@V?$allocator@U?$pair@$$CBUGen_t_0013a700_k4@@UGen_t_0013a700_p12cd@@@_STL@@@2@@_STL@@QAE@ABV01@@Z")
