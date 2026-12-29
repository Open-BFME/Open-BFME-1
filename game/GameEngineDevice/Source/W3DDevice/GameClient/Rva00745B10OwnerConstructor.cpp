// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x00745B10 (977 bytes): the constructor of the 0x24E4-byte owner
// whose matched destructor is 0x007461B0 (Rva00745B10OwnerDestructor.cpp);
// the niladic factory 0x006FBE60 allocates it.  It builds the View base
// (0x0045B8C0), the second base at +0xB4 and SubsystemInterface at +0xFC,
// installs the owner vtables 0x011217A0 / 0x01121790 / 0x01121764, and then
// initialises the members in declaration order.  Vtable 0x011217A0's slot 0
// is the matched W3DView scalar-deleting destructor, so the owner is BFME's
// W3DView; the class keeps the matched destructor's address-token name here.
//
// Shape notes, each measured against retail:
// - The camera move infos (+0x1AC, +0x1E0, +0x208, +0x22C, +0x258) are plain
//   structs holding a ParabolicEase; the owner value-initialises them, which
//   clears each block before the ease constructor runs (as Zero Hour's
//   TRotateCameraInfo etc. hold their ease).
// - Coord3D/Coord2D members zero through inline constructors; those
//   boundaries fix where retail schedules the ease arguments, the EH state
//   stores and the +0x23D8 address it keeps in EDI.
// - The body inlines Rva0073B8C0::setInt23BC(0) (Bfme/Rva0073B8C0Set.cpp),
//   the same object's message-0x451 setter.
// - Scaling +0x23D8.x through a const reference and .y directly reproduces
//   retail's x87 operand order (coordinate first, then the +0xA0 scale).
#include <vector>
#include <string.h>
#include "ascii_string.h"

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?dup_0045c180@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0045C190Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@View@@MAEXPAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?init@W3DView@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?reset@W3DView@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?getID@View@@UAEIXZ" )() throw( ... );
extern "C" void __identifier( "?setValue@Offset68BooleanSetterThunk@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?isZoomLimited@View@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva00745370@W3DView@@UAEPAVDrawable@@PBUICoord2D@@_NW4PickType@@@Z" )() throw( ... );
extern "C" void __identifier( "?iterateDrawablesInRegion@W3DView@@UAEHPAUIRegion2D@@P6A_NPAVDrawable@@PAX@Z2@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0045BA00Slot@View@@UAEXPBURva0045BA00Coord3D@@0II@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0045BA10Slot@View@@UAEXIIII@Z" )() throw( ... );
extern "C" void __identifier( "?rva0045C2F0@View@@UAEXPAUCoord3D@@000M@Z" )() throw( ... );
extern "C" void __identifier( "?setWidth@W3DView@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0045ba30@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setHeight@W3DView@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0045ba50@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setOrigin@W3DView@@UAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?getOrigin@View@@UAEXPAH0@Z" )() throw( ... );
extern "C" void __identifier( "?setCameraTransform@W3DView@@AAEXXZ" )() throw( ... );
extern "C" void __identifier( "?lookAt@W3DView@@UAEXPBUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?initHeightForMap@W3DView@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00742920@W3DView@@UAEHPAUCoord2D@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva007418B0@W3DView@@UAEXPBUCoord3D@@PAVRva007418B0Path@@HHHH@Z" )() throw( ... );
extern "C" void __identifier( "?rva00741250@W3DView@@UAEXPAVRva00741250Source@@HHHHM_N@Z" )() throw( ... );
extern "C" void __identifier( "?is@Rva0073C620@@QBEHH@Z" )() throw( ... );
extern "C" void __identifier( "?setInt23BC@Rva0073B8C0@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva00746150DwordSlot@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeReadyEUE@BfmeViewEUE@@QAEDXZ" )() throw( ... );
extern "C" void __identifier( "?cameraModFinalZoom@W3DView@@UAEXMMM@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva0073C420@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?cameraModFinalTimeMultiplier@W3DView@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?cameraModFinalPitch@W3DView@@UAEXMMM@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva00745FE0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?syncTimers@Rva0073C120Owner@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?cameraModLookToward@W3DView@@UAEXPAUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?cameraModFinalLookToward@W3DView@@UAEXPAUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?cameraModFinalMoveTo@W3DView@@UAEXPAUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva0073D400@@QAEXABVRva0036CA00Str@@0@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva0073D440@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Add_Camera_Shake@W3DView@@UAEXABUCoord3D@@MMM@Z" )() throw( ... );
extern "C" void __identifier( "?get_value@Rva97120Offset268Getter@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00746040DwordField@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?setValue@BfmeValidatedHandle@@QAE_NPAX@Z" )() throw( ... );
extern "C" void __identifier( "?setViewFilterPos@View@@UAEXPBUCoord3D@@_N@Z" )() throw( ... );
extern "C" void __identifier( "?setMode@Rva0073B650@@QAE_NW4FilterModes@@@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0073B540@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva0073B5B0ByteSlot@@QAEXE@Z" )() throw( ... );
extern "C" void __identifier( "?resetCamera@W3DView@@UAEXPBUCoord3D@@HMM@Z" )() throw( ... );
extern "C" void __identifier( "?rotateCamera@W3DView@@UAEXMH_NMM@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeInitGT@BfmeSetupGT@@QAEXHHHHHH@Z" )() throw( ... );
extern "C" void __identifier( "?rotateCameraTowardPosition@W3DView@@UAEXPBVCoord3D@@HMM_N@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva00745FF0ByteField@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00746000DwordField@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?set@Rva00746010DwordSlot@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?setDefaultView@W3DView@@UAEXMMM@Z" )() throw( ... );
extern "C" void __identifier( "?go@Rva0073B8C0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?zoomCamera@W3DView@@UAEXMHMM@Z" )() throw( ... );
extern "C" void __identifier( "?pitchCamera@W3DView@@UAEXMHMM@Z" )() throw( ... );
extern "C" void __identifier( "?cameraUpdate@W3DView@@UAEXMHMM@Z" )() throw( ... );
extern "C" void __identifier( "?cameraUpdateAlternate@W3DView@@UAEXMHMM@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeSetAngleETH@BfmeViewETH@@QAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0045BD10Slot@View@@UBEMXZ" )() throw( ... );
extern "C" void __identifier( "?setPitch@W3DView@@UAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0045BD20FloatGetter@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeReset@Gen_00742DA0@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0045BD30FloatGetter@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?applyDefaultProjection@W3DView@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?getPosition@View@@UAEXPAUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCachePosERV@BfmeHostERV@@QAEPAVBfmeCacheERV@@XZ" )() throw( ... );
extern "C" void __identifier( "?isVisible@Rva0073DF50@@QAE_NPBUCoord3D@@M@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0073ABE0@@QAEMXZ" )() throw( ... );
extern "C" void __identifier( "?setZoom@W3DView@@UAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0045BD80FloatGetter@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?setHeightAboveGround@W3DView@@UAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeOneSMA@BfmeThingSMA@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeTwoSMA@BfmeThingSMA@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setZoomToDefault@W3DView@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0045BDB0FloatGetter@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?setValue@Offset117BooleanSetterThunk@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?getCurrentHeightAboveGround@View@@UAEMXZ" )() throw( ... );
extern "C" void __identifier( "?setCurrentHeightAboveGround@View@@UAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0045BDF0FloatGetter@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?Set_ObjectColor@RenderObjClass@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?setValue@Offset108IntegerSetterThunk@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?getAngle@View@@UAEMXZ" )() throw( ... );
extern "C" void __identifier( "?worldToScreenTriReturn@W3DView@@UAE?AW4WorldToScreenReturn@View@@PBUCoord3D@@PAUICoord2D@@@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0073BB00Ret8@@QAEXII@Z" )() throw( ... );
extern "C" void __identifier( "?screenToTerrain@W3DView@@UAE_NPBUICoord2D@@PAUCoord3D@@_N@Z" )() throw( ... );
extern "C" void __identifier( "?screenToWorldAtZ@W3DView@@UAEXPBUICoord2D@@PAUCoord3D@@M@Z" )() throw( ... );
extern "C" void __identifier( "?getLocation@View@@UAEXPAVViewLocation@@@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Gen0045B670@@QAEXPAUGen0045B670Input@@@Z" )() throw( ... );
extern "C" void __identifier( "?forward@Rva0073B780VCall@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?forward@Rva0073AF80VCall@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0045BE30DwordGetter@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?set@Rva0073B880@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?set@Offset118FlagSetterThunk@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?set@Rva0073B8C0@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?setSerialAuthResult@GameSpyPeerMessageQueue@@QAEXW4SerialAuthResult@@@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0045BEA0FloatGetter@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0045BEB0DwordGetter@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?setSlotRankPoints@GameSpyGameSlot@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeReset@Gen_0073F960@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setValue@Offset116BooleanSetterThunk@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0045BEF0ByteGetter@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?shake@W3DView@@UAEXPBUCoord3D@@W4CameraShakeType@@@Z" )() throw( ... );
extern "C" void __identifier( "?getPitch@View@@UAEMXZ" )() throw( ... );
extern "C" void __identifier( "?setValue@Offset112IntegerSetterThunk@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?calcCameraConstraints@W3DView@@AAEXXZ" )() throw( ... );
extern "C" void __identifier( "?set@Rva00746050PairAssign@@QAEXABUPairRva00746050PairAssign@@@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva00746070FieldAddress@@QAEPADXZ" )() throw( ... );
extern "C" void __identifier( "?createNamedCamera@Rva00745B10Owner@@UAEPAVRva00741830@@ABVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva00743BF0@Rva00743BF0Owner@@QAEXABVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva00746080ByteField@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?rva00743CE0@W3DView@@UAEXHW4ObjectID@@_N1@Z" )() throw( ... );
extern "C" void __identifier( "?get@Offset136IntegerGetterThunk@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?setLayer@Bridge@@QAEXW4PathfindLayerEnum@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva0073D4C0@W3DView@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setValues@Offset140IntegerPairSetterThunk@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?run@Rva0045BFD0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?isValid@Offset140IntegerPairValidityThunk@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?copyTo@Offset140IntegerTripleCopyThunk@@QAEPAHPAH@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0073AC70Ret4@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeSet@@YGX_N@Z" )() throw( ... );
extern "C" void __identifier( "?getFXPitch@W3DView@@UBEMXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAdd@Rva0045C080Owner@@QAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?reset@Offset152IntegerResetThunk@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0045C0D0Owner@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva007460C0ByteField@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?set@Rva007460B0ByteSlot@@QAEXE@Z" )() throw( ... );
extern "C" void __identifier( "?setValues@Offset172IntegerPairSetterThunk@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoB7D0@Rva0045B7D0Base@@QAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCot1258@@YGMM@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoTHE@BfmeThingTHE@@QAEMH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeAngle@@YGMM@Z" )() throw( ... );
extern "C" void __identifier( "?update@Rva0073D8D0@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?forward@Rva00746130VCall@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Offset156FloatGetterThunk@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?get@Offset164FloatGetterThunk@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?Set_Priority@TextureLoadTaskClass@@QAEXW4PriorityType@1@@Z" )() throw( ... );
extern "C" void __identifier( "?setValue@Rva0045C170Owner@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?prependViewToList@View@@MAEPAV1@PAV1@@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0045C1A0Owner@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?ret4@Rva0073AC80Owner@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDUF@BfmeThingDUF@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoARA@BfmeThingARA@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?scale@Rva0073B8C0@@QAEMM@Z" )() throw( ... );
extern "C" void __identifier( "?setViewFilterPos@W3DView@@UAEXPBUCoord3D@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva00743F80@W3DView@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?apply@Rva0073D6D0@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva00746090ByteSlot@@QAEXE@Z" )() throw( ... );
extern "C" void __identifier( "?isMouseLocked@View@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?set@Rva007460D0ByteSlot@@QAEXE@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva007460E0ByteField@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?rva00744360HasClearShot@W3DView@@UAE_NW4ObjectID@@0H@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva00746100ByteSlot@@QAEXE@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva00746110ByteField@@QBEEXZ" )() throw( ... );

extern "C" void __identifier("?build@Rva006E0580State@@QAEXPAVGen_006DFC60@@@Z")() throw(...);
extern "C" void __identifier("?draw@W3DView@@UAEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva007461A0@@WPM@AEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@W3DView@@WPM@AEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@W3DView@@UAEXXZ")() throw(...);

struct Coord2D { Real x, y; Coord2D() : x(0), y(0) {} };
// This unit's Coord3D view emits an inline Coord3D that differs from
// retail's 0x00083330; rename it so only retail-equal copies carry the
// name in the link. The calls in this file are unchanged.
#define Coord3D Coord3D_LocalView
struct Coord3D { Real x, y, z; Coord3D() : x(0), y(0), z(0) {} };

class ParabolicEase
{
public:
	explicit ParabolicEase(Real easeInTime = 0.0f, Real easeOutTime = 0.0f)
		{ setEaseTimes(easeInTime, easeOutTime, 1.0f); }
	void setEaseTimes(Real easeInTime, Real easeOutTime, Real duration);
private:
	Real m_in;
	Real m_out;
};

// Camera move infos: plain data ending in (or holding) an ease; the owner
// value-initialises them, which clears them before the ease constructor runs.
struct TRotateCameraInfo
{
	char m_head[0x14];
	ParabolicEase ease;
	char m_tail[0x14];
};

template <int HEAD>
struct Rva00745B10EasedInfo
{
	char m_head[HEAD];
	ParabolicEase ease;
};

struct Rva00745B10Tail2434
{
	Rva00745B10Tail2434() : m_2434(1.0f), m_2438(false), m_2439(false) {}
	Real m_2434;
	bool m_2438, m_2439;
};

struct Rva00745B10Block2450
{
	Rva00745B10Block2450() : m_2490(0) {}
	char m_gap2450[0x2490 - 0x2450];
	int m_2490;
	char m_gap2494[0x24ac - 0x2494];
};


class Rva007461B0RefCounted
{
public:
	virtual void Delete_This() = 0;
	int NumRefs;
};

class GameMessage
{
public:
	void appendIntegerArgument(int arg);
};

class MessageStream
{
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30();
	virtual GameMessage *appendMessage(int type);	// +0x34
};
extern MessageStream *TheMessageStream;

// Camera path member at +0x280 (CameraPath_ctor.cpp).
class Rva00740AE0BodyView {};
extern "C" void __identifier( "??1Rva00740BC0@@QAE@XZ" )() throw( ... );

class Rva00740AE0
{
public:
	Rva00740AE0();
	// The matched body this destructor reaches, still filed under another name.
	__forceinline ~Rva00740AE0()
	{
		union { void ( *symbol )(); void ( Rva00740AE0BodyView::*member )(); } call;
		call.symbol = &__identifier( "??1Rva00740BC0@@QAE@XZ" );
		( ( ( Rva00740AE0BodyView * )( void * )this )->*call.member )();
	}
private:
	void *m_body[(0x22f4 - 0x280) / 4];
};

class BfmeThingICBodyView {};
extern "C" void __identifier( "??1GiantBirdNested@@UAE@XZ" )() throw( ... );

class BfmeThingIC
{
public:
	BfmeThingIC();
	// The matched body this destructor reaches, still filed under another name.
	__forceinline ~BfmeThingIC()
	{
		union { void ( *symbol )(); void ( BfmeThingICBodyView::*member )(); } call;
		call.symbol = &__identifier( "??1GiantBirdNested@@UAE@XZ" );
		( ( ( BfmeThingICBodyView * )( void * )this )->*call.member )();
	}
private:
	char m_body[0x60];
};

class Rva00459D20
{
public:
	Rva00459D20();
	~Rva00459D20();
private:
	char m_body[8];
};

class Rva006DF550
{
public:
	Rva006DF550();
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
	virtual void v40();
	virtual void rva006DF550Slot44();					// +0x44
	virtual void rva006DF550Slot48(struct Coord3D *a, Real *b);	// +0x48
private:
	char m_body[0x2c - 4];
};

struct Gen_t_00745890_p24cd
{
	char m_body[24];
};

class View
{
public:
	View();
	virtual ~View();
	char m_pad04[0x28 - 4];
	Real m_28;						// +0x28
	char m_pad2c[0x70 - 0x2c];
	Real m_70;						// +0x70
	char m_pad74[0xa0 - 0x74];
	Real m_a0;						// +0xa0
	char m_pada4[0xb4 - 0xa4];
public:
	BFME_TABLE_BASE
	virtual void viewSlot01() = 0;
	virtual void viewSlot02() = 0;
	virtual void viewSlot03() = 0;
	virtual void viewSlot04() = 0;
	virtual void viewSlot05() = 0;
	virtual void viewSlot06() = 0;
	virtual void viewSlot07() = 0;
	virtual void viewSlot08() = 0;
	virtual void viewSlot09() = 0;
	virtual void viewSlot10() = 0;
	virtual void viewSlot11() = 0;
	virtual void viewSlot12() = 0;
	virtual void viewSlot13() = 0;
	virtual void viewSlot14() = 0;
	virtual void viewSlot15() = 0;
	virtual void viewSlot16() = 0;
	virtual void viewSlot17() = 0;
	virtual void viewSlot18() = 0;
	virtual void viewSlot19() = 0;
	virtual void viewSlot20() = 0;
	virtual void viewSlot21() = 0;
	virtual void viewSlot22() = 0;
	virtual void viewSlot23() = 0;
	virtual void viewSlot24() = 0;
	virtual void viewSlot25() = 0;
	virtual void viewSlot26() = 0;
	virtual void viewSlot27() = 0;
	virtual void viewSlot28() = 0;
	virtual void viewSlot29() = 0;
	virtual void viewSlot30() = 0;
	virtual void viewSlot31() = 0;
	virtual void viewSlot32() = 0;
	virtual void viewSlot33() = 0;
	virtual void viewSlot34() = 0;
	virtual void viewSlot35() = 0;
	virtual void viewSlot36() = 0;
	virtual void viewSlot37() = 0;
	virtual void viewSlot38() = 0;
	virtual void viewSlot39() = 0;
	virtual void viewSlot40() = 0;
	virtual void viewSlot41() = 0;
	virtual void viewSlot42() = 0;
	virtual void viewSlot43() = 0;
	virtual void viewSlot44() = 0;
	virtual void viewSlot45() = 0;
	virtual void viewSlot46() = 0;
	virtual void viewSlot47() = 0;
	virtual void viewSlot48() = 0;
	virtual void viewSlot49() = 0;
	virtual void viewSlot50() = 0;
	virtual void viewSlot51() = 0;
	virtual void viewSlot52() = 0;
	virtual void viewSlot53() = 0;
	virtual void viewSlot54() = 0;
	virtual void viewSlot55() = 0;
	virtual void viewSlot56() = 0;
	virtual void viewSlot57() = 0;
	virtual void viewSlot58() = 0;
	virtual void viewSlot59() = 0;
	virtual void viewSlot60() = 0;
	virtual void viewSlot61() = 0;
	virtual void viewSlot62() = 0;
	virtual void viewSlot63() = 0;
	virtual void viewSlot64() = 0;
	virtual void viewSlot65() = 0;
	virtual void viewSlot66() = 0;
	virtual void viewSlot67() = 0;
	virtual void viewSlot68() = 0;
	virtual void viewSlot69() = 0;
	virtual void viewSlot70() = 0;
	virtual void viewSlot71() = 0;
	virtual void viewSlot72() = 0;
	virtual void viewSlot73() = 0;
	virtual void viewSlot74() = 0;
	virtual void viewSlot75() = 0;
	virtual void viewSlot76() = 0;
	virtual void viewSlot77() = 0;
	virtual void viewSlot78() = 0;
	virtual void viewSlot79() = 0;
	virtual void viewSlot80() = 0;
	virtual void viewSlot81() = 0;
	virtual void viewSlot82() = 0;
	virtual void viewSlot83() = 0;
	virtual void viewSlot84() = 0;
	virtual void viewSlot85() = 0;
	virtual void viewSlot86() = 0;
	virtual void viewSlot87() = 0;
	virtual void viewSlot88() = 0;
	virtual void viewSlot89() = 0;
	virtual void viewSlot90() = 0;
	virtual void viewSlot91() = 0;
	virtual void viewSlot92() = 0;
	virtual void viewSlot93() = 0;
	virtual void viewSlot94() = 0;
	virtual void viewSlot95() = 0;
	virtual void viewSlot96() = 0;
	virtual void viewSlot97() = 0;
	virtual void viewSlot98() = 0;
	virtual void viewSlot99() = 0;
	virtual void viewSlot100() = 0;
	virtual void viewSlot101() = 0;
	virtual void viewSlot102() = 0;
	virtual void viewSlot103() = 0;
	virtual void viewSlot104() = 0;
	virtual void viewSlot105() = 0;
	virtual void viewSlot106() = 0;
	virtual void viewSlot107() = 0;
	virtual void viewSlot108() = 0;
	virtual void viewSlot109() = 0;
	virtual void viewSlot110() = 0;
	virtual void viewSlot111() = 0;
	virtual void viewSlot112() = 0;
	virtual void viewSlot113() = 0;
	virtual void viewSlot114() = 0;
	virtual void viewSlot115() = 0;
	virtual void viewSlot116() = 0;
	virtual void viewSlot117() = 0;
	virtual void viewSlot118() = 0;
	virtual void viewSlot119() = 0;
	virtual void viewSlot120() = 0;
	virtual void viewSlot121() = 0;
	virtual void viewSlot122() = 0;
	virtual void viewSlot123() = 0;
	virtual void viewSlot124() = 0;
	virtual void viewSlot125() = 0;
	virtual void viewSlot126() = 0;
	virtual void viewSlot127() = 0;
	virtual void viewSlot128() = 0;
	virtual void viewSlot129() = 0;
	virtual void viewSlot130() = 0;
	virtual void viewSlot131() = 0;
	virtual void viewSlot132() = 0;
	virtual void viewSlot133() = 0;
	virtual void viewSlot134() = 0;
	virtual void viewSlot135() = 0;
	virtual void viewSlot136() = 0;
	virtual void viewSlot137() = 0;
	virtual void viewSlot138() = 0;
	virtual void viewSlot139() = 0;
	virtual void viewSlot140() = 0;
	virtual void viewSlot141() = 0;
	virtual void viewSlot142() = 0;
	virtual void viewSlot143() = 0;
	virtual void viewSlot144() = 0;
	virtual void viewSlot145() = 0;
	virtual void viewSlot146() = 0;
	virtual void viewSlot147() = 0;
	virtual void viewSlot148() = 0;
	virtual void viewSlot149() = 0;
	virtual void viewSlot150() = 0;
	virtual void viewSlot151() = 0;
	virtual void viewSlot152() = 0;
	virtual void viewSlot153() = 0;
	virtual void viewSlot154() = 0;
	virtual void viewSlot155() = 0;
	virtual void viewSlot156() = 0;
	virtual void viewSlot157() = 0;
};

class Rva007461B0BaseS
{
public:
	Rva007461B0BaseS() {}
	virtual ~Rva007461B0BaseS() {}
	char m_pad04[0x2c - 4];
	struct Zero { int v; Zero() : v(0) {} } m_2c;	// +0xe0 in the owner
	char m_pad30[0x48 - 0x30];
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Rva007461B0BaseS, "?build@Rva006E0580State@@QAEXPAVGen_006DFC60@@@Z" )
};

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	char *m_name;
	BFME_TABLE_BASE
	virtual void table2Slot01() = 0;
	BFME_TABLE_SLOT( table2Slot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void table2Slot04() = 0;
	virtual void table2Slot05() = 0;
	BFME_TABLE_SLOT( table2Slot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( table2Slot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class Rva00745B10Owner : public View, public Rva007461B0BaseS, public SubsystemInterface
{
public:
	Rva00745B10Owner();
	virtual ~Rva00745B10Owner();

	void setInt23BC(int arg)
	{
		if (arg != m_int23BC)
		{
			if (TheMessageStream)
			{
				GameMessage *msg = TheMessageStream->appendMessage(0x451);
				msg->appendIntegerArgument(arg);
				return;
			}
			m_int23BC = arg;
		}
	}

private:
	Rva007461B0RefCounted *m_104;
	Rva007461B0RefCounted *m_108;
	int m_10c;
	int m_110;
	bool m_114;
	bool m_115;
	int m_118, m_11c;
	Coord3D m_120;
	Coord3D m_12c;
	int m_138;
	char m_gap13c[0x1a4 - 0x13c];
	ParabolicEase m_1a4;
	TRotateCameraInfo m_rcInfo;
	bool m_doingRotateCamera;
	Rva00745B10EasedInfo<0x1c> m_1e0;
	bool m_byte204;
	Rva00745B10EasedInfo<0x18> m_zcInfo;
	bool m_doingZoomCamera;
	Rva00745B10EasedInfo<0x20> m_22c;
	bool m_byte254;
	Rva00745B10EasedInfo<0x1c> m_258;
	bool m_byte27C;
	bool m_flag27D;
	Rva00740AE0 m_280;
	BfmeThingIC m_22f4;
	int m_int2354;
	BfmeThingIC m_2358;
	bool m_byte23B8;
	int m_int23BC;
	bool m_23c0;
	int m_23c4;
	bool m_23c8;
	_STL::vector<Gen_t_00745890_p24cd> m_23cc;
	Coord3D m_23d8;
	Coord2D m_23e4;
	Real m_23ec, m_23f0, m_23f4;
	Real m_23f8;
	char m_gap23fc[0x240c - 0x23fc];
	bool m_240c;
	int m_2410, m_2414, m_2418, m_241c, m_2420, m_2424;
	bool m_2428, m_2429, m_242a;
	AsciiString m_242c;
	AsciiString m_2430;
	Rva00745B10Tail2434 m_2434;
	int m_int243C, m_int2440, m_int2444;
	Rva00459D20 m_2448;
	Rva00745B10Block2450 m_2450;
	int m_24ac;
	bool m_24b0;
	int m_24b4;
	Rva006DF550 m_24b8;
public:
	BFME_TABLE_SLOT( table2Slot01, SubsystemInterface, "?handle@Rva007461A0@@WPM@AEXXZ" )
	BFME_TABLE_SLOT( table2Slot04, SubsystemInterface, "?reset@W3DView@@WPM@AEXXZ" )
	BFME_TABLE_SLOT( table2Slot05, SubsystemInterface, "?update@W3DView@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot07, SubsystemInterface, "?draw@W3DView@@UAEXXZ" )
public:
	BFME_TABLE_SLOT( viewSlot01, View, "?dup_0045c180@@YAXXZ" )
	BFME_TABLE_SLOT( viewSlot02, View, "?name@Rva0045C190Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( viewSlot03, View, "?xfer@View@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( viewSlot04, View, "?init@W3DView@@UAEXXZ" )
	BFME_TABLE_SLOT( viewSlot05, View, "?reset@W3DView@@UAEXXZ" )
	BFME_TABLE_SLOT( viewSlot06, View, "?getID@View@@UAEIXZ" )
	BFME_TABLE_SLOT( viewSlot07, View, "?setValue@Offset68BooleanSetterThunk@@QAEX_N@Z" )
	BFME_TABLE_SLOT( viewSlot08, View, "?isZoomLimited@View@@UAE_NXZ" )
	BFME_TABLE_SLOT( viewSlot09, View, "?rva00745370@W3DView@@UAEPAVDrawable@@PBUICoord2D@@_NW4PickType@@@Z" )
	BFME_TABLE_SLOT( viewSlot10, View, "?iterateDrawablesInRegion@W3DView@@UAEHPAUIRegion2D@@P6A_NPAVDrawable@@PAX@Z2@Z" )
	BFME_TABLE_SLOT( viewSlot11, View, "?Rva0045BA00Slot@View@@UAEXPBURva0045BA00Coord3D@@0II@Z" )
	BFME_TABLE_SLOT( viewSlot12, View, "?Rva0045BA10Slot@View@@UAEXIIII@Z" )
	BFME_TABLE_SLOT( viewSlot13, View, "?rva0045C2F0@View@@UAEXPAUCoord3D@@000M@Z" )
	BFME_TABLE_SLOT( viewSlot14, View, "?setWidth@W3DView@@UAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot15, View, "?m@Gen_0045ba30@@QAEHXZ" )
	BFME_TABLE_SLOT( viewSlot16, View, "?setHeight@W3DView@@UAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot17, View, "?m@Gen_0045ba50@@QAEHXZ" )
	BFME_TABLE_SLOT( viewSlot18, View, "?setOrigin@W3DView@@UAEXHH@Z" )
	BFME_TABLE_SLOT( viewSlot19, View, "?getOrigin@View@@UAEXPAH0@Z" )
	BFME_TABLE_SLOT( viewSlot20, View, "?setCameraTransform@W3DView@@AAEXXZ" )
	BFME_TABLE_SLOT( viewSlot21, View, "?lookAt@W3DView@@UAEXPBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( viewSlot22, View, "?initHeightForMap@W3DView@@UAEXXZ" )
	BFME_TABLE_SLOT( viewSlot23, View, "?rva00742920@W3DView@@UAEHPAUCoord2D@@@Z" )
	BFME_TABLE_SLOT( viewSlot24, View, "?rva007418B0@W3DView@@UAEXPBUCoord3D@@PAVRva007418B0Path@@HHHH@Z" )
	BFME_TABLE_SLOT( viewSlot25, View, "?rva00741250@W3DView@@UAEXPAVRva00741250Source@@HHHHM_N@Z" )
	BFME_TABLE_SLOT( viewSlot26, View, "?is@Rva0073C620@@QBEHH@Z" )
	BFME_TABLE_SLOT( viewSlot27, View, "?setInt23BC@Rva0073B8C0@@QAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot28, View, "?set@Rva00746150DwordSlot@@QAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot29, View, "?bfmeReadyEUE@BfmeViewEUE@@QAEDXZ" )
	BFME_TABLE_SLOT( viewSlot30, View, "?cameraModFinalZoom@W3DView@@UAEXMMM@Z" )
	BFME_TABLE_SLOT( viewSlot31, View, "?set@Rva0073C420@@QAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot32, View, "?cameraModFinalTimeMultiplier@W3DView@@UAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot33, View, "?cameraModFinalPitch@W3DView@@UAEXMMM@Z" )
	BFME_TABLE_SLOT( viewSlot34, View, "?apply@Rva00745FE0@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot35, View, "?syncTimers@Rva0073C120Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot36, View, "?cameraModLookToward@W3DView@@UAEXPAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( viewSlot37, View, "?cameraModFinalLookToward@W3DView@@UAEXPAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( viewSlot38, View, "?cameraModFinalMoveTo@W3DView@@UAEXPAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( viewSlot39, View, "?set@Rva0073D400@@QAEXABVRva0036CA00Str@@0@Z" )
	BFME_TABLE_SLOT( viewSlot40, View, "?apply@Rva0073D440@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot41, View, "?Add_Camera_Shake@W3DView@@UAEXABUCoord3D@@MMM@Z" )
	BFME_TABLE_SLOT( viewSlot42, View, "?get_value@Rva97120Offset268Getter@@QAEIXZ" )
	BFME_TABLE_SLOT( viewSlot43, View, "?get@Rva00746040DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( viewSlot44, View, "?setValue@BfmeValidatedHandle@@QAE_NPAX@Z" )
	BFME_TABLE_SLOT( viewSlot45, View, "?setViewFilterPos@View@@UAEXPBUCoord3D@@_N@Z" )
	BFME_TABLE_SLOT( viewSlot46, View, "?setMode@Rva0073B650@@QAE_NW4FilterModes@@@Z" )
	BFME_TABLE_SLOT( viewSlot47, View, "?Rva0073B540@@YGXHH@Z" )
	BFME_TABLE_SLOT( viewSlot48, View, "?set@Rva0073B5B0ByteSlot@@QAEXE@Z" )
	BFME_TABLE_SLOT( viewSlot49, View, "?resetCamera@W3DView@@UAEXPBUCoord3D@@HMM@Z" )
	BFME_TABLE_SLOT( viewSlot50, View, "?rotateCamera@W3DView@@UAEXMH_NMM@Z" )
	BFME_TABLE_SLOT( viewSlot51, View, "?bfmeInitGT@BfmeSetupGT@@QAEXHHHHHH@Z" )
	BFME_TABLE_SLOT( viewSlot52, View, "?rotateCameraTowardPosition@W3DView@@UAEXPBVCoord3D@@HMM_N@Z" )
	BFME_TABLE_SLOT( viewSlot53, View, "?get@Rva00745FF0ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( viewSlot54, View, "?get@Rva00746000DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( viewSlot55, View, "?set@Rva00746010DwordSlot@@QAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot56, View, "?setDefaultView@W3DView@@UAEXMMM@Z" )
	BFME_TABLE_SLOT( viewSlot57, View, "?go@Rva0073B8C0@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot58, View, "?zoomCamera@W3DView@@UAEXMHMM@Z" )
	BFME_TABLE_SLOT( viewSlot59, View, "?pitchCamera@W3DView@@UAEXMHMM@Z" )
	BFME_TABLE_SLOT( viewSlot60, View, "?cameraUpdate@W3DView@@UAEXMHMM@Z" )
	BFME_TABLE_SLOT( viewSlot61, View, "?cameraUpdateAlternate@W3DView@@UAEXMHMM@Z" )
	BFME_TABLE_SLOT( viewSlot62, View, "?bfmeSetAngleETH@BfmeViewETH@@QAEXM@Z" )
	BFME_TABLE_SLOT( viewSlot63, View, "?Rva0045BD10Slot@View@@UBEMXZ" )
	BFME_TABLE_SLOT( viewSlot64, View, "?setPitch@W3DView@@UAEXM@Z" )
	BFME_TABLE_SLOT( viewSlot65, View, "?get@Rva0045BD20FloatGetter@@QBEMXZ" )
	BFME_TABLE_SLOT( viewSlot66, View, "?bfmeReset@Gen_00742DA0@@QAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot67, View, "?get@Rva0045BD30FloatGetter@@QBEMXZ" )
	BFME_TABLE_SLOT( viewSlot68, View, "?applyDefaultProjection@W3DView@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot69, View, "?getPosition@View@@UAEXPAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( viewSlot70, View, "?bfmeCachePosERV@BfmeHostERV@@QAEPAVBfmeCacheERV@@XZ" )
	BFME_TABLE_SLOT( viewSlot71, View, "?isVisible@Rva0073DF50@@QAE_NPBUCoord3D@@M@Z" )
	BFME_TABLE_SLOT( viewSlot72, View, "?get@Rva0073ABE0@@QAEMXZ" )
	BFME_TABLE_SLOT( viewSlot73, View, "?setZoom@W3DView@@UAEXM@Z" )
	BFME_TABLE_SLOT( viewSlot74, View, "?get@Rva0045BD80FloatGetter@@QBEMXZ" )
	BFME_TABLE_SLOT( viewSlot75, View, "?setHeightAboveGround@W3DView@@UAEXM@Z" )
	BFME_TABLE_SLOT( viewSlot76, View, "?bfmeOneSMA@BfmeThingSMA@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot77, View, "?bfmeTwoSMA@BfmeThingSMA@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot78, View, "?setZoomToDefault@W3DView@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot79, View, "?get@Rva0045BDB0FloatGetter@@QBEMXZ" )
	BFME_TABLE_SLOT( viewSlot80, View, "?setValue@Offset117BooleanSetterThunk@@QAEX_N@Z" )
	BFME_TABLE_SLOT( viewSlot81, View, "?getCurrentHeightAboveGround@View@@UAEMXZ" )
	BFME_TABLE_SLOT( viewSlot82, View, "?setCurrentHeightAboveGround@View@@UAEXM@Z" )
	BFME_TABLE_SLOT( viewSlot83, View, "?get@Rva0045BDF0FloatGetter@@QBEMXZ" )
	BFME_TABLE_SLOT( viewSlot84, View, "?Set_ObjectColor@RenderObjClass@@QAEXI@Z" )
	BFME_TABLE_SLOT( viewSlot85, View, "?setValue@Offset108IntegerSetterThunk@@QAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot86, View, "?getAngle@View@@UAEMXZ" )
	BFME_TABLE_SLOT( viewSlot87, View, "?worldToScreenTriReturn@W3DView@@UAE?AW4WorldToScreenReturn@View@@PBUCoord3D@@PAUICoord2D@@@Z" )
	BFME_TABLE_SLOT( viewSlot88, View, "?invoke@Rva0073BB00Ret8@@QAEXII@Z" )
	BFME_TABLE_SLOT( viewSlot89, View, "?screenToTerrain@W3DView@@UAE_NPBUICoord2D@@PAUCoord3D@@_N@Z" )
	BFME_TABLE_SLOT( viewSlot90, View, "?screenToWorldAtZ@W3DView@@UAEXPBUICoord2D@@PAUCoord3D@@M@Z" )
	BFME_TABLE_SLOT( viewSlot91, View, "?getLocation@View@@UAEXPAVViewLocation@@@Z" )
	BFME_TABLE_SLOT( viewSlot92, View, "?apply@Gen0045B670@@QAEXPAUGen0045B670Input@@@Z" )
	BFME_TABLE_SLOT( viewSlot93, View, "?forward@Rva0073B780VCall@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot94, View, "?forward@Rva0073AF80VCall@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot95, View, "?get@Rva0045BE30DwordGetter@@QBEHXZ" )
	BFME_TABLE_SLOT( viewSlot96, View, "?set@Rva0073B880@@QAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot97, View, "?set@Offset118FlagSetterThunk@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot98, View, "?set@Rva0073B8C0@@QAEXHH@Z" )
	BFME_TABLE_SLOT( viewSlot99, View, "?setSerialAuthResult@GameSpyPeerMessageQueue@@QAEXW4SerialAuthResult@@@Z" )
	BFME_TABLE_SLOT( viewSlot100, View, "?get@Rva0045BEA0FloatGetter@@QBEMXZ" )
	BFME_TABLE_SLOT( viewSlot101, View, "?get@Rva0045BEB0DwordGetter@@QBEHXZ" )
	BFME_TABLE_SLOT( viewSlot102, View, "?setSlotRankPoints@GameSpyGameSlot@@QAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot103, View, "?bfmeReset@Gen_0073F960@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot104, View, "?setValue@Offset116BooleanSetterThunk@@QAEX_N@Z" )
	BFME_TABLE_SLOT( viewSlot105, View, "?get@Rva0045BEF0ByteGetter@@QBE_NXZ" )
	BFME_TABLE_SLOT( viewSlot106, View, "?shake@W3DView@@UAEXPBUCoord3D@@W4CameraShakeType@@@Z" )
	BFME_TABLE_SLOT( viewSlot107, View, "?getPitch@View@@UAEMXZ" )
	BFME_TABLE_SLOT( viewSlot108, View, "?setValue@Offset112IntegerSetterThunk@@QAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot109, View, "?calcCameraConstraints@W3DView@@AAEXXZ" )
	BFME_TABLE_SLOT( viewSlot110, View, "?set@Rva00746050PairAssign@@QAEXABUPairRva00746050PairAssign@@@Z" )
	BFME_TABLE_SLOT( viewSlot111, View, "?get@Rva00746070FieldAddress@@QAEPADXZ" )
	BFME_TABLE_SLOT( viewSlot112, View, "?createNamedCamera@Rva00745B10Owner@@UAEPAVRva00741830@@ABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( viewSlot113, View, "?rva00743BF0@Rva00743BF0Owner@@QAEXABVAsciiString@@@Z" )
	BFME_TABLE_SLOT( viewSlot114, View, "?get@Rva00746080ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( viewSlot115, View, "?rva00743CE0@W3DView@@UAEXHW4ObjectID@@_N1@Z" )
	BFME_TABLE_SLOT( viewSlot116, View, "?get@Offset136IntegerGetterThunk@@QBEHXZ" )
	BFME_TABLE_SLOT( viewSlot117, View, "?setLayer@Bridge@@QAEXW4PathfindLayerEnum@@@Z" )
	BFME_TABLE_SLOT( viewSlot118, View, "?rva0073D4C0@W3DView@@UAEXXZ" )
	BFME_TABLE_SLOT( viewSlot119, View, "?setValues@Offset140IntegerPairSetterThunk@@QAEXHH@Z" )
	BFME_TABLE_SLOT( viewSlot120, View, "?run@Rva0045BFD0@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot121, View, "?isValid@Offset140IntegerPairValidityThunk@@QBE_NXZ" )
	BFME_TABLE_SLOT( viewSlot122, View, "?copyTo@Offset140IntegerTripleCopyThunk@@QAEPAHPAH@Z" )
	BFME_TABLE_SLOT( viewSlot123, View, "?invoke@Rva0073AC70Ret4@@QAEXI@Z" )
	BFME_TABLE_SLOT( viewSlot124, View, "?bfmeSet@@YGX_N@Z" )
	BFME_TABLE_SLOT( viewSlot125, View, "?getFXPitch@W3DView@@UBEMXZ" )
	BFME_TABLE_SLOT( viewSlot126, View, "?bfmeAdd@Rva0045C080Owner@@QAEXM@Z" )
	BFME_TABLE_SLOT( viewSlot127, View, "?reset@Offset152IntegerResetThunk@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot128, View, "?get@Rva0045C0D0Owner@@QBEMXZ" )
	BFME_TABLE_SLOT( viewSlot129, View, "?get@Rva007460C0ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( viewSlot130, View, "?set@Rva007460B0ByteSlot@@QAEXE@Z" )
	BFME_TABLE_SLOT( viewSlot131, View, "?setValues@Offset172IntegerPairSetterThunk@@QAEXHH@Z" )
	BFME_TABLE_SLOT( viewSlot132, View, "?bfmeGoB7D0@Rva0045B7D0Base@@QAEXM@Z" )
	BFME_TABLE_SLOT( viewSlot133, View, "?bfmeCot1258@@YGMM@Z" )
	BFME_TABLE_SLOT( viewSlot134, View, "?bfmeGoTHE@BfmeThingTHE@@QAEMH@Z" )
	BFME_TABLE_SLOT( viewSlot135, View, "?bfmeAngle@@YGMM@Z" )
	BFME_TABLE_SLOT( viewSlot136, View, "?update@Rva0073D8D0@@QAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot137, View, "?forward@Rva00746130VCall@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot138, View, "?get@Offset156FloatGetterThunk@@QBEMXZ" )
	BFME_TABLE_SLOT( viewSlot139, View, "?get@Offset164FloatGetterThunk@@QBEMXZ" )
	BFME_TABLE_SLOT( viewSlot140, View, "?Set_Priority@TextureLoadTaskClass@@QAEXW4PriorityType@1@@Z" )
	BFME_TABLE_SLOT( viewSlot141, View, "?setValue@Rva0045C170Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot142, View, "?prependViewToList@View@@MAEPAV1@PAV1@@Z" )
	BFME_TABLE_SLOT( viewSlot143, View, "?get@Rva0045C1A0Owner@@QBEHXZ" )
	BFME_TABLE_SLOT( viewSlot144, View, "?ret4@Rva0073AC80Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( viewSlot145, View, "?bfmeGoDUF@BfmeThingDUF@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot146, View, "?bfmeGoARA@BfmeThingARA@@QAEXXZ" )
	BFME_TABLE_SLOT( viewSlot147, View, "?scale@Rva0073B8C0@@QAEMM@Z" )
	BFME_TABLE_SLOT( viewSlot148, View, "?setViewFilterPos@W3DView@@UAEXPBUCoord3D@@@Z" )
	BFME_TABLE_SLOT( viewSlot149, View, "?rva00743F80@W3DView@@UAEXXZ" )
	BFME_TABLE_SLOT( viewSlot150, View, "?apply@Rva0073D6D0@@UAEXI@Z" )
	BFME_TABLE_SLOT( viewSlot151, View, "?set@Rva00746090ByteSlot@@QAEXE@Z" )
	BFME_TABLE_SLOT( viewSlot152, View, "?isMouseLocked@View@@UAE_NXZ" )
	BFME_TABLE_SLOT( viewSlot153, View, "?set@Rva007460D0ByteSlot@@QAEXE@Z" )
	BFME_TABLE_SLOT( viewSlot154, View, "?get@Rva007460E0ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( viewSlot155, View, "?rva00744360HasClearShot@W3DView@@UAE_NW4ObjectID@@0H@Z" )
	BFME_TABLE_SLOT( viewSlot156, View, "?set@Rva00746100ByteSlot@@QAEXE@Z" )
	BFME_TABLE_SLOT( viewSlot157, View, "?get@Rva00746110ByteField@@QBEEXZ" )
};

Rva00745B10Owner::Rva00745B10Owner()
	: m_104(0), m_108(0), m_10c(15), m_110(9), m_114(false), m_115(false), m_118(0), m_11c(0), m_138(0),
	  m_rcInfo(), m_doingRotateCamera(false), m_1e0(), m_byte204(false), m_zcInfo(), m_doingZoomCamera(false), m_22c(), m_byte254(false), m_258(),
	  m_byte27C(false), m_flag27D(false),
	  m_int2354(0),
	  m_byte23B8(false), m_int23BC(0), m_23c0(false), m_23c4(0), m_23c8(true),
	  m_23ec(0), m_23f0(0), m_23f4(0),
	  m_23f8(10.0f),
	  m_240c(false), m_2410(0), m_2414(0), m_2418(0), m_241c(0), m_2420(0), m_2424(0),
	  m_2428(false), m_2429(false), m_242a(false),
	  m_int243C(0), m_int2440(0), m_int2444(0),
	  m_24ac(0), m_24b0(false), m_24b4(0)
{
	m_24b8.rva006DF550Slot44();
	m_24b8.rva006DF550Slot48(&m_23d8, &m_28);
	{
		const Real &scale = m_a0;
		m_23d8.x *= scale;
	}
	m_23d8.y *= m_a0;
	m_23cc.reserve(50);
	m_70 = 1.0f;
	setInt23BC(0);
}
