// DrawModule with the 59 slots of the retail vftable at 0x00D21BA8.
//
// The Zero Hour header has 32 slots in another order.  BFME's Module has no
// memory pool base, so the pool getter and crc are not in the table, and the
// slots from 13 on differ.  Every slot forwards to its retail body.  A derived
// class names the slots its own retail table replaces; the virtual functions
// the Zero Hour headers declare follow after the retail slots.
//
// Common/Module.h is reached earlier through Drawable.h.  A source that uses
// this header therefore starts with
//     #define DrawableModule ZeroHourDrawableModule
// and this header then declares BFME's DrawableModule.

#pragma once

#ifndef __DRAW_MODULE_H_
#define __DRAW_MODULE_H_

#include "Common/GameType.h"
#include "Common/Module.h"
#include "Common/ModelState.h"
#include "GameClient/Color.h"
#include "../../../../../game/GameEngine/Include/Common/bfme_table_slot.h"

#undef DrawableModule

class Matrix3D;
class RenderCost;
class OBBoxClass;
class ObjectDrawInterface;
class DebrisDrawInterface;
class TracerDrawInterface;
class RopeDrawInterface;
class LaserDrawInterface;
class FXList;

extern "C" void __identifier( "?m@Gen_001139d0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva0074FF70Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva001139A0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva0074FF80@DrawModule@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setHidden@DrawModule@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0074ffa0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva0074FFC0@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva0074FFB0@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?noop@Rva0074FFD0Object@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?rva0074FFE0@DrawModule@@UAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?rva0074FFF0@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750000@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?callTwo@Rva00750010@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750020@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750030@DrawModule@@UAEXII@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750040@DrawModule@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00750050@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750060@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750070@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?noop@Rva00750080Owner@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750090@DrawModule@@UAEXIII@Z" )() throw( ... );
extern "C" void __identifier( "?rva007500A0@DrawModule@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva007500B0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva007500C0@DrawModule@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva007500D0@DrawModule@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ" )() throw( ... );
extern "C" void __identifier( "?rva00750160@DrawModule@@UAEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00750170GetFloat@@YAMXZ" )() throw( ... );
extern "C" void __identifier( "?rva00750180@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750190@DrawModule@@UAEXII@Z" )() throw( ... );
extern "C" void __identifier( "?rva007501A0@DrawModule@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva007501B0Ret4@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva007501C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva007501D0@DrawModule@@QAEXII@Z" )() throw( ... );
extern "C" void __identifier( "?rva007501E0@DrawModule@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva007501F0@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750200@DrawModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?rva00750210@DrawModule@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeCondition4Callback@DrawModule@@QAEXXZ" )() throw( ... );

class DrawableModule
{
public:
	DrawableModule( Thing *thing, const ModuleData *moduleData );
	BFME_TABLE_BASE

protected:
	virtual ~DrawableModule();
	const ModuleData *getModuleData() const { return m_moduleData; }
	Drawable *getDrawable() { return m_drawable; }
	const Drawable *getDrawable() const { return m_drawable; }

private:
	const ModuleData *m_moduleData;		// +0x04
	Drawable *m_drawable;			// +0x08
};

class DrawModule : public DrawableModule
{
public:
	DrawModule( Thing *thing, const ModuleData *moduleData );
	static ModuleType getModuleType() { return MODULETYPE_DRAW; }
	static Int getInterfaceMask() { return MODULEINTERFACE_DRAW; }

protected:
	virtual ~DrawModule();

public:
	BFME_TABLE_SLOT( drawModuleSlot01, DrawableModule, "?m@Gen_001139d0@@QAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot02, DrawableModule, "?name@Rva0074FF70Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( drawModuleSlot03, DrawableModule, "?invoke@Rva001139A0CallThenFlagPair@@QAEXPAVFlagPairTarget@@@Z" )
	virtual void drawModuleSlot04() = 0;
	BFME_TABLE_SLOT( drawModuleSlot05, DrawableModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot06, DrawableModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot07, DrawableModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot08, DrawableModule, "?b_00113b70@@YAXXZ" )
	virtual void drawModuleSlot09() = 0;
	virtual void drawModuleSlot10() = 0;
	virtual void drawModuleSlot11() = 0;
	virtual void drawModuleSlot12() = 0;
	BFME_TABLE_SLOT( drawModuleSlot13, DrawableModule, "?rva0074FF80@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot14, DrawableModule, "?setHidden@DrawModule@@UAEX_N@Z" )
	BFME_TABLE_SLOT( drawModuleSlot15, DrawableModule, "?m@Gen_0074ffa0@@QAE_NXZ" )
	BFME_TABLE_SLOT( drawModuleSlot16, DrawableModule, "?rva0074FFC0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot17, DrawableModule, "?rva0074FFB0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot18, DrawableModule, "?noop@Rva0074FFD0Object@@QAEXHH@Z" )
	BFME_TABLE_SLOT( drawModuleSlot19, DrawableModule, "?rva0074FFE0@DrawModule@@UAEXM@Z" )
	BFME_TABLE_SLOT( drawModuleSlot20, DrawableModule, "?rva0074FFF0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot21, DrawableModule, "?rva00750000@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot22, DrawableModule, "?callTwo@Rva00750010@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( drawModuleSlot23, DrawableModule, "?rva00750020@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot24, DrawableModule, "?rva00750030@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( drawModuleSlot25, DrawableModule, "?rva00750040@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot26, DrawableModule, "?rva00750050@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot27, DrawableModule, "?rva00750060@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot28, DrawableModule, "?rva00750070@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot29, DrawableModule, "?noop@Rva00750080Owner@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( drawModuleSlot30, DrawableModule, "?rva00750090@DrawModule@@UAEXIII@Z" )
	BFME_TABLE_SLOT( drawModuleSlot31, DrawableModule, "?rva007500A0@DrawModule@@UAEXXZ" )
	virtual void drawModuleSlot32() = 0;
	BFME_TABLE_SLOT( drawModuleSlot33, DrawableModule, "?Rva007500B0@@YAXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot34, DrawableModule, "?rva007500C0@DrawModule@@UBE_NXZ" )
	virtual void drawModuleSlot35() = 0;
	virtual void drawModuleSlot36() = 0;
	BFME_TABLE_SLOT( drawModuleSlot37, DrawableModule, "?rva007500D0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( drawModuleSlot38, DrawableModule, "?getObjectDrawInterface@DrawModule@@UBEPBVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot39, DrawableModule, "?getObjectDrawInterface@DrawModule@@UAEPAVObjectDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot40, DrawableModule, "?getDebrisDrawInterface@DrawModule@@UBEPBVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot41, DrawableModule, "?getDebrisDrawInterface@DrawModule@@UAEPAVDebrisDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot42, DrawableModule, "?getRopeDrawInterface@DrawModule@@UBEPBVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot43, DrawableModule, "?getRopeDrawInterface@DrawModule@@UAEPAVRopeDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot44, DrawableModule, "?getLaserDrawInterface@DrawModule@@UBEPBVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot45, DrawableModule, "?getLaserDrawInterface@DrawModule@@UAEPAVLaserDrawInterface@@XZ" )
	BFME_TABLE_SLOT( drawModuleSlot46, DrawableModule, "?rva00750160@DrawModule@@UAEPAXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot47, DrawableModule, "?Rva00750170GetFloat@@YAMXZ" )
	BFME_TABLE_SLOT( drawModuleSlot48, DrawableModule, "?rva00750180@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot49, DrawableModule, "?rva00750190@DrawModule@@UAEXII@Z" )
	BFME_TABLE_SLOT( drawModuleSlot50, DrawableModule, "?rva007501A0@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( drawModuleSlot51, DrawableModule, "?Rva007501B0Ret4@@YGXH@Z" )
	BFME_TABLE_SLOT( drawModuleSlot52, DrawableModule, "?Rva007501C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot53, DrawableModule, "?rva007501D0@DrawModule@@QAEXII@Z" )
	BFME_TABLE_SLOT( drawModuleSlot54, DrawableModule, "?rva007501E0@DrawModule@@UAEXXZ" )
	BFME_TABLE_SLOT( drawModuleSlot55, DrawableModule, "?rva007501F0@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot56, DrawableModule, "?rva00750200@DrawModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( drawModuleSlot57, DrawableModule, "?rva00750210@DrawModule@@UBE_NXZ" )
	BFME_TABLE_SLOT( drawModuleSlot58, DrawableModule, "?bfmeCondition4Callback@DrawModule@@QAEXXZ" )

protected:
	// Not in the retail table.  Pure, so that the table names no missing body.
	virtual void crc( Xfer *xfer ) = 0;
	virtual void xfer( Xfer *xfer ) = 0;
	virtual void loadPostProcess( void ) = 0;
};

inline DrawModule::DrawModule( Thing *thing, const ModuleData* moduleData ) : DrawableModule( thing, moduleData ) { }
inline DrawModule::~DrawModule() { }
//-------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------
/** VARIOUS MODULE INTERFACES */
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
class DebrisDrawInterface
{
public:
	virtual void setModelName(AsciiString name, Color color, ShadowType t) = 0;
	virtual void setAnimNames(AsciiString initial, AsciiString flying, AsciiString final, const FXList* finalFX) = 0;
};

//-------------------------------------------------------------------------------------------------
class TracerDrawInterface
{
public:
	virtual void setTracerParms(Real speed, Real length, Real width, const RGBColor& color, Real initialOpacity) = 0;
};

//-------------------------------------------------------------------------------------------------
class RopeDrawInterface
{
public:
	virtual void initRopeParms(Real length, Real width, const RGBColor& color, Real wobbleLen, Real wobbleAmp, Real wobbleRate) = 0;
	virtual void setRopeCurLen(Real length) = 0;
	virtual void setRopeSpeed(Real curSpeed, Real maxSpeed, Real accel) = 0;
};

class LaserDrawInterface
{
public:
	virtual Real getLaserTemplateWidth() const = 0;
};

//-------------------------------------------------------------------------------------------------
class ObjectDrawInterface
{
public:

	// this method must ONLY be called from the client, NEVER From the logic, not even indirectly.
	virtual Bool clientOnly_getRenderObjInfo(Coord3D* pos, Real* boundingSphereRadius, Matrix3D* transform) const = 0;

	// (gth) C&C3 adding these accessors to render object properties
	virtual Bool clientOnly_getRenderObjBoundBox(OBBoxClass * boundbox) const = 0;
	virtual Bool clientOnly_getRenderObjBoneTransform(const AsciiString & boneName,Matrix3D * set_tm) const = 0;
	/**
		Find the bone(s) with the given name and return their positions and/or transforms in the given arrays.
		We look for a bone named "boneNamePrefixQQ", where QQ is 01, 02, 03, etc, starting at the
		value of "startIndex". Want to look for just a specific boneName with no numeric suffix?
		just pass zero (0) for startIndex. (no, we never look for "boneNamePrefix00".)
		We copy up to 'maxBones' into the array(s), and return the total count found.

		NOTE: this returns the positions and transform for the "ideal" model... that is,
		at its default rotation and scale, located at (0,0,0). You'll have to concatenate
		an Object's position and transform onto these in order to move 'em into "world space"!

		NOTE: this isn't very fast. Please call it sparingly and cache the result.
	*/
	virtual Int getPristineBonePositionsForConditionState(const ModelConditionFlags& condition, const char* boneNamePrefix, Int startIndex, Coord3D* positions, Matrix3D* transforms, Int maxBones) const = 0;
	virtual Int getCurrentBonePositions(const char* boneNamePrefix, Int startIndex, Coord3D* positions, Matrix3D* transforms, Int maxBones) const = 0;
	virtual Bool getCurrentWorldspaceClientBonePositions(const char* boneName, Matrix3D& transform) const = 0;
	virtual Bool getProjectileLaunchOffset(const ModelConditionFlags& condition, WeaponSlotType wslot, Int specificBarrelToUse, Matrix3D* launchPos, WhichTurretType tur, Coord3D* turretRotPos, Coord3D* turretPitchPos) const = 0;
	virtual void updateProjectileClipStatus( UnsignedInt shotsRemaining, UnsignedInt maxShots, WeaponSlotType slot ) = 0; ///< This will do the show/hide work if ProjectileBoneFeedbackEnabled is set.
	virtual void updateDrawModuleSupplyStatus( Int maxSupply, Int currentSupply ) = 0; ///< This will do visual feedback on Supplies carried
	virtual void notifyDrawModuleDependencyCleared( ) = 0; ///< if you were waiting for something before you drew, it's ready now

	virtual void setHidden(Bool h) = 0;
	virtual void replaceModelConditionState(const ModelConditionFlags& a) = 0;
	virtual void replaceIndicatorColor(Color color) = 0;
	virtual Bool handleWeaponFireFX(WeaponSlotType wslot, Int specificBarrelToUse, const FXList* fxl, Real weaponSpeed, const Coord3D* victimPos, Real damageRadius) = 0;
	virtual Int getBarrelCount(WeaponSlotType wslot) const = 0;

	virtual void setSelectable(Bool selectable) = 0;

	/**
		This call says, "I want the current animation (if any) to take n frames to complete a single cycle".
		If it's a looping anim, each loop will take n frames. someday, we may want to add the option to insert
		"pad" frames at the start and/or end, but for now, we always just "stretch" the animation to fit.
		Note that you must call this AFTER setting the condition codes.
	*/
	virtual void setAnimationLoopDuration(UnsignedInt numFrames) = 0;

	/**
		similar to the above, but assumes that the current state is a "ONCE",
		and is smart about transition states... if there is a transition state
		"inbetween", it is included in the completion time.
	*/
	virtual void setAnimationCompletionTime(UnsignedInt numFrames) = 0;
	virtual Bool updateBonesForClientParticleSystems( void ) = 0;///< this will reposition particle systems on the fly ML

	//Kris: Manually set a drawable's current animation to specific frame.
	virtual void setAnimationFrame( int frame ) = 0;

	/**
	  This call is used to pause or resume an animation.
	*/
	virtual void setPauseAnimation(Bool pauseAnim) = 0;

	virtual void updateSubObjects() = 0;
	virtual void showSubObject( const AsciiString& name, Bool show ) = 0;

	/**
		This call asks, "In the current animation (if any) how far along are you, from 0.0f to 1.0f".
	*/
#ifdef ALLOW_ANIM_INQUIRIES
// srj sez: not sure if this is a good idea, for net sync reasons...
	virtual Real getAnimationScrubScalar( void ) const { return 0.0f;};
#endif
};

//-------------------------------------------------------------------------------------------------

class RenderCost
{
public:
	RenderCost(void) { clear(); }
	~RenderCost(void) { }

	void	clear(void) { m_drawCallCount = m_sortedMeshCount = m_boneCount = m_skinMeshCount = m_shadowDrawCount = 0; }
	void	addDrawCalls(int count) { m_drawCallCount += count; }
	void	addSortedMeshes(int count) { m_sortedMeshCount += count; }
	void	addSkinMeshes(int count) { m_skinMeshCount += count; }
	void	addBones(int count) { m_boneCount += count; }
	void	addShadowDrawCalls(int count) { m_shadowDrawCount += count; }

	int		getDrawCallCount(void) { return m_drawCallCount; }
	int		getSortedMeshCount(void) { return m_sortedMeshCount; }
	int		getSkinMeshCount(void) { return m_skinMeshCount; }
	int		getBoneCount(void) { return m_boneCount; }
	int		getShadowDrawCount(void) { return m_shadowDrawCount; }

protected:

	int		m_drawCallCount;
	int		m_sortedMeshCount;
	int		m_skinMeshCount;
	int		m_boneCount;
	int		m_shadowDrawCount;
};


#endif // __DRAWMODULE_H_

