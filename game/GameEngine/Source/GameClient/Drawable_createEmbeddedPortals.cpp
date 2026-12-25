// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Drawable::createEmbeddedPortals, retail RVA 0x0041BAC0 (695 bytes). For every
// draw module that offers portal bones it asks for each embedded portal record,
// collects up to ten matching bone positions of the object, and makes a chain of
// linked "#embed" waypoints that the pathfinder registers as portals.
// Identity: ea_evidence.csv (chain+direct, strong); the BFME 2 body with the same
// "#embed" name, the 0x7FFFFFFE id and the same two draw-module slots is
// Drawable::createEmbeddedPortals. The names of the slots, of the record and of the
// members are descriptive; their offsets come from the retail body.

#define _STLP_NO_EXCEPTIONS 1
#include <vector>
#include "ascii_string.h"

// class-gate: allow Coord3D the local array needs the matched native constructor (0x00083330) and destructor (0x0005BC40); the canonical Lib header is a member-less POD
struct Coord3D
{
	Coord3D();
	~Coord3D();

	float x;
	float y;
	float z;
};

class Matrix3D;
class Waypoint;

class Pathfinder
{
public:
	void rva003D84A0(Waypoint *portal);
};

class AI
{
public:
	Pathfinder *pathfinder() const { return m_pathfinder; }
	unsigned char m_lead[0x0C];
	Pathfinder *m_pathfinder;
};
extern AI *TheAI;

struct EmbeddedPortalInfo
{
	int m_extra;
	AsciiString m_boneName;
};

class DrawablePortalBones
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
	virtual void slot60(); virtual void slot64(); virtual void slot68(); virtual void slot6C();
	virtual void slot70(); virtual void slot74(); virtual void slot78(); virtual void slot7C();
	virtual void slot80(); virtual void slot84(); virtual void slot88(); virtual void slot8C();
	virtual void slot90(); virtual void slot94();
	virtual bool getEmbeddedPortal(int index, EmbeddedPortalInfo *info);
};

class DrawModule
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
	virtual void slot60(); virtual void slot64(); virtual void slot68(); virtual void slot6C();
	virtual void slot70(); virtual void slot74(); virtual void slot78(); virtual void slot7C();
	virtual void slot80(); virtual void slot84(); virtual void slot88(); virtual void slot8C();
	virtual void slot90(); virtual void slot94(); virtual void slot98();
	virtual DrawablePortalBones *getPortalBones();
};

class Object
{
public:
	int getMultiLogicalBonePosition(const char *boneNamePrefix, int maxBones,
		Coord3D *positions, Matrix3D *transforms, bool convertToWorld, int extra) const;
};

class Waypoint
{
public:
	Waypoint(int id, AsciiString name, const Coord3D *position, AsciiString label1,
		AsciiString label2, AsciiString label3, bool biDirectional, int extra, AsciiString label4);
	virtual ~Waypoint();
	// Links are one-way entries; the target also remembers its last linker at +0x40.
	void addLink(Waypoint *link)
	{
		if (m_numLinks < 8)
			m_links[m_numLinks++] = link;
		link->m_lastLinker = this;
	}

	unsigned char m_lead[0x20 - 4];
	Waypoint *m_links[8];
	Waypoint *m_lastLinker;
	unsigned char m_gap44[8];
	int m_numLinks;
	unsigned char m_tail[0xB0 - 0x50];
};

// The pathfinder's portal registration at 0x003D84A0 keeps its address name.
static inline void registerRecord(Waypoint *portal)
{
	Pathfinder *registry = TheAI->pathfinder();
	registry->rva003D84A0(portal);
}

class Drawable
{
public:
	void createEmbeddedPortals();

	unsigned char m_lead[0xFC];
	Object *m_object;
	unsigned char m_gap100[0x50];
	DrawModule **m_drawModules;
	unsigned char m_gap154[0x1A4];
	std::vector<Waypoint *> m_portals;
};

void Drawable::createEmbeddedPortals()
{
	Object *obj = m_object;
	for (DrawModule **dm = m_drawModules; *dm; ++dm)
	{
		DrawablePortalBones *bones = (*dm)->getPortalBones();
		if (!bones)
			continue;
		EmbeddedPortalInfo info;
		for (int i = 0; bones->getEmbeddedPortal(i, &info); ++i)
		{
			Coord3D positions[10];
			int count = obj->getMultiLogicalBonePosition(info.m_boneName.str(), 10, positions, 0, true, 0);
			if (count < 2)
				continue;
			Waypoint *prev = 0;
			for (int j = 0; j < count; ++j)
			{
				Waypoint *portal = new Waypoint(0x7ffffffe, AsciiString("#embed"), &positions[j],
					AsciiString::TheEmptyString, AsciiString::TheEmptyString, AsciiString::TheEmptyString,
					false, info.m_extra, AsciiString::TheEmptyString);
				registerRecord(portal);
				if (prev)
				{
					prev->addLink(portal);
					portal->addLink(prev);
				}
				prev = portal;
				m_portals.push_back(portal);
			}
		}
	}
}
