// ?parseSidesDataChunkAt0019BF40@Rva0019BE80SidesList@@QAE_NAAVDataChunkInput@@PAUDataChunkInfo@@@Z
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath
// Primary body: 1197B / 47 relocations EXACT modulo relocation slots.
// BFME's user memberwise Coord3D copy constructor is absent from the canonical
// POD header; the canonical view emits 1181B and 616 masked differences here.
// Native receiver/role and RET8 extent: identity_evidence/0019bf40-sideslist-bound-parser.md.
// The member spelling is address-qualified because the original EA name is unproven.
// Reference-expression handoff: attempt_support/20261113-0019bf40-reference-accessors.md.
// class-gate: allow Coord3D exact 1197B body needs BFME's nontrivial memberwise copy constructor; canonical POD emits 1181B with 616 masked differences

typedef int Int;

enum ErrorCode
{
	ERROR_BASE = 0xdead0001,
	ERROR_CORRUPT_FILE_FORMAT = (ERROR_BASE + 0x0004)
};

class Dict
{
public:
	~Dict() { releaseData(); }

private:
	void releaseData();
	void *m_data;
};

#include "ascii_string.h"
struct Coord3D
{
    Coord3D() {}
    Coord3D(const Coord3D &that) : x(that.x), y(that.y), z(that.z) {}
    float x, y, z;
};
struct DataChunkInfo
{
	AsciiString m_label;			// +0x00
	AsciiString m_parentLabel;		// +0x04
	unsigned short m_version;		// +0x08
};

class DataChunkInput
{
public:
	int readInt();
	char readByte();
	float readReal();
	Dict readDict();
	AsciiString readAsciiString();
	bool parse(void *userData);
};

class Q1Forwardee0000871A { public: void handle(int node); };
extern "C" int _bfmeVftVE[];
class BfmeParserRegistrationVE
{
public:
    ~BfmeParserRegistrationVE()
    {
        m_vftable = _bfmeVftVE;
        ((Q1Forwardee0000871A *)m_table)->handle((int)m_parser);
    }
protected:
    void *m_vftable;
    DataChunkInput *m_table;
    void *m_parser;
};
class Rva00352810ParserRegistration : public BfmeParserRegistrationVE
{
public:
    Rva00352810ParserRegistration(void *dataContext, void *localList,
        DataChunkInput *table, AsciiString *labelOverride);
    bool parse(DataChunkInput &, const AsciiString &);
private:
    void *m_0c;
    void *m_10;
};

class ScriptList
{
public:
	virtual ~ScriptList();
};

class BuildListInfo;

class Rva0019BE80TeamRec
{
public:
	void clear();
	int append(const Dict *dict);

private:
	unsigned char m_layout[0x1c];
};

// One 0x18-byte side record; bfmeInitCMC is the pinned initializer already
// proven by SidesListAddPlayerByTemplate.cpp's addSide-equivalent call.
class BfmeItemCMC
{
public:
	void bfmeInitCMC(void *dict);

	BuildListInfo *m_buildList;		// +0x00
private:
	unsigned char m_pad04[4];		// +0x04 (Dict m_dict)
public:
	ScriptList *m_scripts;			// +0x08
    ScriptList *getScriptList() { return m_scripts; }
    void setScriptList(ScriptList *scripts) { m_scripts = scripts; }
private:
	unsigned char m_pad0c[0x0c];		// +0x0c..+0x18 (Rva0019BE80UnicodeStrings)
};

class BuildListInfo
{
public:
	virtual ~BuildListInfo();
	BuildListInfo();
    void setInitiallyBuilt(bool value) { m_initiallyBuilt = value; }
    void setWhiner(bool value) { m_whiner = value; }
    void setUnsellable(bool value) { m_unsellable = value; }
    void setRepairable(bool value) { m_repairable = value; }
    BuildListInfo *getNext() const { return m_next; }
    void setNextBuildList(BuildListInfo *next) { m_next = next; }
    void setLocation(Coord3D loc) { m_location=loc; }
    void setBuildingName(AsciiString name) { m_buildingName=name; }
    void setTemplateName(AsciiString name) { m_templateName=name; }
    void setScript(AsciiString name) { m_script=name; }

	AsciiString m_buildingName;		// +0x04 (after the compiler's own vptr)
	AsciiString m_templateName;		// +0x08
	Coord3D m_location; // +0x0c
	unsigned char m_pad18[8];		// +0x18..+0x20
	float m_angle;				// +0x20
	unsigned char m_initiallyBuilt;	// +0x24
	unsigned char m_pad25[3];
	int m_numRebuilds;			// +0x28
	BuildListInfo *m_next;			// +0x2c
	AsciiString m_script;			// +0x30
	int m_health;				// +0x34
	unsigned char m_whiner;			// +0x38
	unsigned char m_unsellable;		// +0x39
	unsigned char m_repairable;		// +0x3a
    unsigned char m_remaining3b[0x8c-0x3b];
};

typedef char BuildListSize[sizeof(BuildListInfo)==0x8c?1:-1];

class Rva0019BE80SidesList
{
public:
	bool parseSidesDataChunkAt0019BF40(DataChunkInput &file, DataChunkInfo *info);
    int getNumSides() { return m_numSides; }

private:
	void clearSideStorageAt0019B4C0();
    BfmeItemCMC *getSideInfo(int index) { return index>=0 && index<m_numSides ? &m_sides[index] : 0; }

	unsigned char m_prefix[0x28];
	int m_numSides;				// +0x28
	BfmeItemCMC m_sides[32];		// +0x2c
	int m_numSkirmishSides;
	BfmeItemCMC m_skirmishSides[32];
	Rva0019BE80TeamRec m_teamrec;		// +0x630
	Rva0019BE80TeamRec m_skirmishTeamrec;	// +0x64c
	unsigned char m_flag668;		// +0x668
};

bool Rva0019BE80SidesList::parseSidesDataChunkAt0019BF40(DataChunkInput &file, DataChunkInfo *info)
{
	// TheSidesList->clear(): clearSideStorageAt0019B4C0() + both TeamRec
	// clears + m_flag668=1, inlined (matches the landed reset()/
	// clearSidesAndTeamsAt0019BE50 body exactly).
	clearSideStorageAt0019B4C0();
	m_teamrec.clear();
	m_skirmishTeamrec.clear();
	m_flag668 = 1;

	if (info->m_version >= 6)
		m_flag668 = (file.readByte() != 0) ? 1 : 0;
    else
        m_flag668 = 1;

	Int count = file.readInt();
	clearSideStorageAt0019B4C0();		// TheSidesList->emptySides();

	for (Int i = 0; i < count; i++)
	{
		if (i >= 32)
			break;

		Dict d = file.readDict();

		if (m_numSides < 32)
		{
			int oldCount=m_numSides;
            m_numSides=oldCount+1;
            m_sides[oldCount].bfmeInitCMC((void *)&d);
		}

		Int buildCount = file.readInt();
		if (buildCount > 9999)
			buildCount = 0;

		for (Int j = 0; j < buildCount; j++)
		{
			BuildListInfo *pBuildList = new BuildListInfo();

			pBuildList->setBuildingName(file.readAsciiString());
			pBuildList->setTemplateName(file.readAsciiString());

            Coord3D loc;
            loc.x=file.readReal();
            loc.y=file.readReal();
            loc.z=file.readReal();
            loc.z=0;
            pBuildList->setLocation(loc);
			pBuildList->m_angle = file.readReal();
			pBuildList->setInitiallyBuilt(file.readByte());
			pBuildList->m_numRebuilds = file.readInt();

			if (info->m_version >= 3)
			{
				pBuildList->setScript(file.readAsciiString());
				pBuildList->m_health = file.readInt();
				pBuildList->setWhiner(file.readByte());
				pBuildList->setUnsellable(file.readByte());
				pBuildList->setRepairable(file.readByte());
			}

			// SidesInfo::addToBuildList(pBuildList, j), inlined; the side
			// pointer is the same bounds-checked getSideInfo(i) accessor
			// shape used at the tail script-retrieval loop below.
			BfmeItemCMC *side = getSideInfo(i);
			BuildListInfo *pCur = 0;
			Int position = j;
			while (position)
			{
				position--;
				if (pCur == 0)
				{
					pCur = side->m_buildList;
				}
				else
				{
					if (pCur->getNext())
						pCur = pCur->getNext();
					else
						break;
				}
			}
			if (pCur == 0)
			{
				pBuildList->setNextBuildList(side->m_buildList);
				side->m_buildList = pBuildList;
			}
			else
			{
				pBuildList->setNextBuildList(pCur->getNext());
				pCur->setNextBuildList(pBuildList);
			}
		}
	}

	if (info->m_version >= 2 && info->m_version < 5)
	{
		count = file.readInt();
		m_teamrec.clear();
		m_skirmishTeamrec.clear();
		for (Int t = 0; t < count; t++)
		{
			Dict teamDict = file.readDict();
			m_teamrec.append(&teamDict);
		}
	}

	if (info->m_version < 5) {
	ScriptList *scripts[32];
	count=0;
	Rva00352810ParserRegistration reg((void *)&scripts[0], (void *)&count, &file, (AsciiString *)info);

	if (!file.parse(0))
		throw ERROR_CORRUPT_FILE_FORMAT;

	for (Int k = 0; k < count; k++)
	{
		if (k < getNumSides())
		{
			ScriptList *pSL = getSideInfo(k)->getScriptList();
			if (pSL)
				delete pSL;
			getSideInfo(k)->setScriptList(scripts[k]);
		}
		else
		{
			if (scripts[k])
				delete scripts[k];
		}
		scripts[k] = 0;
	}

	}

	return true;
}
