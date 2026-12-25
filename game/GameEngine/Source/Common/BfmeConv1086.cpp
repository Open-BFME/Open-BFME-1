// Open-BFME5 conversions.

class BfmeD1086
{
public:
	void bfmeClose1086(void);
};

class BfmeQ1086;

class BfmeA1086
{
public:
	void bfmeDrop1086A(int *a);
};

class BfmeB1086
{
public:
	void bfmeDrop1086B(int *a);
};

class BfmeC1086
{
public:
	void bfmeDel1086(BfmeQ1086 *a);
};

// Retail's global at 0x012ED5B8 is `PartitionManager *ThePartitionManager`
// (game/GameEngine/Source/GameLogic/Object/PartitionManager.cpp defines it).
// Declare it under that exact spelling; the narrow call view is cast in.
class PartitionManager;
extern PartitionManager *ThePartitionManager;
class CollisionManager;
extern CollisionManager *TheCollisionManager;

// Retail 0x012F060C: use the existing data owner; retain the local pointee view.
extern class LuaScriptEngine *TheLuaScriptEngine;

class BfmeQ1086
{
public:
	void bfmeGo1086A(void);
	char m_bfmePad[0x6c];
	int m_bfme6c;
	int m_bfme70;
	char m_bfmePad1[0x2f4];
	char m_bfme368;
	char m_bfmePad2[0x47];
	BfmeD1086 *m_bfme3b0;
	int m_bfme3b4;
	int m_bfme3b8;
};

void BfmeQ1086::bfmeGo1086A(void)
{
	if (m_bfme3b0)
		m_bfme3b0->bfmeClose1086();
	if (m_bfme3b4)
		((BfmeA1086 *)ThePartitionManager)->bfmeDrop1086A(&m_bfme6c);
	if (m_bfme3b8)
		(*reinterpret_cast<BfmeB1086 **>(&TheCollisionManager))->bfmeDrop1086B(&m_bfme70);
	if (reinterpret_cast<BfmeC1086 *>(TheLuaScriptEngine))
		reinterpret_cast<BfmeC1086 *>(TheLuaScriptEngine)->bfmeDel1086(this);
	m_bfme368 = 0;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bfmeDel1086@BfmeC1086@@QAEXPAVBfmeQ1086@@@Z=?rva002E4180@Rva0012F060COwner@@QAEXPAVObject@@@Z")
#pragma comment(linker, "/alternatename:?bfmeDrop1086B@BfmeB1086@@QAEXPAH@Z=?m@Gen_009a25a0@@QAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeDrop1086A@BfmeA1086@@QAEXPAH@Z=?m@Gen_009f2670@@QAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeClose1086@BfmeD1086@@QAEXXZ=?makeDirty@PartitionData@@QAEXXZ")
