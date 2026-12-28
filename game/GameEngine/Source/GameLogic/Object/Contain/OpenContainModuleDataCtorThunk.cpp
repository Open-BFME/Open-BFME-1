// ??0OpenContainModuleData@@QAE@XZ
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Open-BFME5: ??0OpenContainModuleData@@QAE@XZ, retail 0x00227200, 398 bytes.
//
// OpenContainModuleData is the constructor identity: the body installs vtable
// 0x010AC338, while the Cave vtable 0x0108F288 is installed by the separate
// 28-byte ??0CaveContainModuleData at 0x0012AB50 (which calls this body as its
// base, then reinstalls the vtable and writes +0x168 = m_caveIndexData). The
// Open factory 0x001159E0 allocates 0x168 and keeps the installed vtable; the
// Cave factory 0x0012ABC0 allocates 0x16C and repeats that reinstall.
// Proof: targets/game/reverse/identity_evidence/00227200-open-vs-cave-contain.md.
//
// Every member offset below is read off the body, not guessed: each one is a
// store or a subobject-construction site in the 398 bytes at 0x00227200.  Where
// a name would claim a meaning the bytes do not carry, the name keeps the
// offset.
//
// Three levers recover the old bank's scheduling/register residue:
//   - unsigned words[3] cleared with memset at +0x12C;
//   - the three-pointer AsciiString vector at +0x158, erase at 0x00065960;
//   - m_sounds.clear() before the plain +0x164 = 100 store.
//
#define _STLP_NO_EXCEPTIONS 1
#include <memory>
#include "ascii_string.h"

// The unwind funclets of 0x00227200 reach these destructors by ILT: the base
// 0x000374D4 -> 0x00122D40, the handles 0x0001A401 -> 0x0039D550, the lists
// 0x0003E21B -> 0x00129BB0 and 0x00038DF2. The handle constructor is 0x003A0410.
// 0x01336E50 is the object Rva00C6DC10StaticInit.cpp defines without const.
#pragma comment(linker, "/alternatename:??1Gen_dtor_00125260@@UAE@XZ=?m@Gen_00122d40@@QAEXXZ")
#pragma comment(linker, "/alternatename:??0AttributeHandleStandIn@@QAE@XZ=??0Gen003A0410@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1Gen_uwm_0003e21b@@QAE@XZ=?j_0003e21b@@YAXXZ")
#pragma comment(linker, "/alternatename:??1Gen_uwm_00038df2@@QAE@XZ=?j_00038df2@@YAXXZ")
#pragma comment(linker, "/alternatename:?Rva01336E50EmptyString@@3VAsciiString@@B=?Rva01336E50EmptyString@@3VAsciiString@@A")
// The clear at the end calls the erase instance at 0x00065960 (ILT 0x00024C17).
#pragma comment(linker, "/alternatename:?erase@Rva0076F980Mid@@QAEPAVAsciiString@@PAV2@0@Z=?erase@?$vector@UGen_t_00065960_p4cd@@V?$allocator@UGen_t_00065960_p4cd@@@_STL@@@_STL@@QAEPAUGen_t_00065960_p4cd@@PAU3@0@Z")
#pragma comment(linker, "/alternatename:??1Rva0076F980Mid@@QAE@XZ=??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ")
// The twelve bytes of _STL::vector<AsciiString>, without its COMDAT copies.
class Rva0076F980Mid
{
public:
	Rva0076F980Mid() : m_start( 0 ), m_finish( 0 ), m_endOfStorage( 0 ) {}
	~Rva0076F980Mid();
	AsciiString *erase( AsciiString *first, AsciiString *last );
	void clear() { erase( m_start, m_finish ); }

private:
	AsciiString *m_start;
	AsciiString *m_finish;
	AsciiString *m_endOfStorage;
};

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );

// The vptr-bearing base the body installs at +0x00.  Retail never touches
// +0x04, and the base's own constructor is trivial, so the derived constructor
// installs the derived vtable directly (the same elision
// LargeGroupBonusUpdateModuleDataCtor.cpp records for its base).
class Gen_dtor_00125260
{
public:
	virtual ~Gen_dtor_00125260();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( Gen_dtor_00125260 )
	BFME_MODULE_DATA_OWN_SLOTS( Gen_dtor_00125260 )
};

// Already-landed base module data constructor, byte-verified at retail
// 0x002551A0 in game/GameEngine/Source/GameLogic/Object/Die/DieMuxDataConstructor.cpp.
// 0x2C bytes, which is exactly the gap retail leaves between the +0x08
// subobject-construction site and the +0x34 AudioEventRTS.
class Rva002551A0DieMuxData
{
public:
	Rva002551A0DieMuxData();

private:
	int m_deathTypes;
	int m_veterancyLevels;
	int m_exemptStatus[3];
	int m_requiredStatus[3];
	float m_damageAmountRequired;
	float m_minKillerAngle;
	float m_maxKillerAngle;
};

// Already-landed interned attribute handle, byte-verified at retail 0x003A0410
// in game/GameEngine/Source/GameLogic/Object/Update/Gen003A0410Constructor.cpp.
class AttributeHandleStandIn
{
public:
	AttributeHandleStandIn();
	~AttributeHandleStandIn();

private:
	unsigned int m_handle;
};

// BFME's AudioEventRTS is 0x70 bytes (vptr + 0x6C of storage) and its
// two-argument constructor is the retail call the body makes twice.  The
// mirrored declaration is game/GameEngineDevice/Source/W3DDevice/GameClient/
// Drawable/Draw/W3DTruckDrawConstructor.cpp.
class AudioEventRTS
{
public:
	AudioEventRTS( const AsciiString &eventName, int extra );
	virtual ~AudioEventRTS();

private:
	char m_storage[ 0x6C ];
};

// ?Rva01336E50EmptyString@@3VAsciiString@@B - the global the body pushes for
// both AudioEventRTS constructions.
#define Rva01336E50EmptyString AsciiString::TheEmptyString

// Retail calls 0x0082E540 for the fixed 0x24/0x3C nodes below. Its
// freelist/lock/refill body is the pooled __node_alloc<true,0>::_M_allocate;
// use the authentic public entry point, whose <=128 branch reaches it.

// The first self-linked container, at +0x11C.  The body allocates exactly one
// 0x24-byte node, points both of the node's links at the node itself, and the
// object holds just the node pointer.
struct Rva00211CListNode
{
	Rva00211CListNode *m_next;
	Rva00211CListNode *m_prev;
	unsigned char m_value[ 0x1C ];
};

class Gen_uwm_0003e21b
{
public:
	~Gen_uwm_0003e21b();

	Gen_uwm_0003e21b()
	{
		m_node = 0;
		Rva00211CListNode *node = static_cast<Rva00211CListNode *>(
			_STL::__node_alloc<true, 0>::allocate( sizeof( Rva00211CListNode ) ) );
		node->m_next = node;
		node->m_prev = node;
		m_node = node;
	}

private:
	Rva00211CListNode *m_node;
};

// The second self-linked container, at +0x120.  The body allocates exactly one
// 0x3C-byte node, zeroes its two leading words, points the node's two links at
// the node itself, and the object holds the node pointer plus a zero word.  The
// node's leading word is written as a byte store and the second as a dword
// store, which is what the body does.
struct Rva002120ListNode
{
	unsigned char m_zero0;
	unsigned int m_zero4;
	Rva002120ListNode *m_next;
	Rva002120ListNode *m_prev;
	unsigned char m_rest[ 0x2C ];
};

class Gen_uwm_00038df2
{
public:
	~Gen_uwm_00038df2();

	Gen_uwm_00038df2()
	{
		m_node = 0;
		m_node = static_cast<Rva002120ListNode *>(
			_STL::__node_alloc<true, 0>::allocate( sizeof( Rva002120ListNode ) ) );
		m_word124 = 0;
		m_node->m_zero0 = 0;
		m_node->m_zero4 = 0;
		m_node->m_next = m_node;
		m_node->m_prev = m_node;
	}

private:
	Rva002120ListNode *m_node;
	unsigned int m_word124;
};

// Retail constructor EH state 7 reaches vector<AsciiString> destructor
// 0x000658A0 via ILT 0x00026AB2 (Rva0076F980Mid above).
#include <string.h>
class Rva00212CThreePointer {
public:
 Rva00212CThreePointer() { memset(m_words,0,sizeof(m_words)); }
private:
 unsigned int m_words[3];
};
typedef Rva0076F980Mid Rva002158StringVector;

class OpenContainModuleData : public Gen_dtor_00125260
{
public:
	OpenContainModuleData();
	virtual ~OpenContainModuleData();

private:
	unsigned int m_word04;                             // +0x04, untouched by retail
	Rva002551A0DieMuxData m_dieMuxData;                 // +0x08, ctor called
	AudioEventRTS m_enterSound;                         // +0x34, ctor called
	AudioEventRTS m_exitSound;                          // +0xA4, ctor called
	AttributeHandleStandIn m_handle114;                            // +0x114, ctor called
	AttributeHandleStandIn m_handle118;                            // +0x118, ctor called
	Gen_uwm_0003e21b m_list11C;                            // +0x11C
	Gen_uwm_00038df2 m_list120;                            // +0x120
	unsigned int m_word128;                             // +0x128, untouched by retail
	Rva00212CThreePointer m_three12C;                   // +0x12C
	float m_real138;                                    // +0x138
	unsigned int m_damagePercentageToUnits;                             // +0x13C
	int m_containMax;                                   // +0x140
	int m_numberOfExitPaths;                            // +0x144
	unsigned int m_word148;                             // +0x148
	bool m_flag14C;                                     // +0x14C
	bool m_allowAlliesInside;                                     // +0x14D
	bool m_allowEnemiesInside;                                     // +0x14E
	bool m_allowNeutralInside;                                     // +0x14F
	bool m_flag150;                                     // +0x150
	bool m_flag151;                                     // +0x151
	bool m_flag152;                                     // +0x152
	bool m_flag153;                                     // +0x153
	bool m_flag154;                                     // +0x154
	bool m_passengersInTurret;                                     // +0x155
	bool m_flag156;                                     // +0x156
	Rva002158StringVector m_sounds;                     // +0x158
	unsigned int m_doorOpenTime;                       // +0x164

public:
	BFME_TABLE_SLOT( moduleDataSlot06, Gen_dtor_00125260, "?m@Gen_00115f10@@QAE_NXZ" )
};

// ??0OpenContainModuleData@@QAE@XZ
OpenContainModuleData::OpenContainModuleData()
	: m_enterSound( Rva01336E50EmptyString, 0 )
	, m_exitSound( Rva01336E50EmptyString, 0 )
{
	m_containMax = -1;
	m_real138 = -1000.0f;
	m_passengersInTurret = false;
	m_numberOfExitPaths = 1;
	m_damagePercentageToUnits = 0;
	m_word148 = 1;
	m_flag14C = false;
	m_allowAlliesInside = true;
	m_allowEnemiesInside = true;
	m_allowNeutralInside = true;
	m_flag150 = true;
	m_flag151 = true;
	m_flag152 = true;
	m_flag153 = false;
	m_flag154 = true;
	m_flag156 = false;
	m_sounds.clear();
	m_doorOpenTime = 100;
}

typedef char VerifyDieMuxSize[sizeof( Rva002551A0DieMuxData ) == 0x2C ? 1 : -1];
typedef char VerifyAudioSize[sizeof( AudioEventRTS ) == 0x70 ? 1 : -1];
typedef char VerifyHandleSize[sizeof( AttributeHandleStandIn ) == 4 ? 1 : -1];
typedef char VerifyList11CSize[sizeof( Gen_uwm_0003e21b ) == 4 ? 1 : -1];
typedef char VerifyList120Size[sizeof( Gen_uwm_00038df2 ) == 8 ? 1 : -1];
typedef char VerifyThree12CSize[sizeof( Rva00212CThreePointer ) == 12 ? 1 : -1];
typedef char VerifyVectorSize[sizeof( Rva002158StringVector ) == 12 ? 1 : -1];
typedef char VerifyObjectSize[sizeof( OpenContainModuleData ) == 0x168 ? 1 : -1];
