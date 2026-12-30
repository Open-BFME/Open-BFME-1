#ifndef BFME_OBJECT_HELPERS_H
#define BFME_OBJECT_HELPERS_H

// Include ahead of the reference headers of the four helper modules.
//
// The classes are the reference ones, except that their constructors are only
// declared: retail's own are matched in Object/Helper/ and store retail's
// tables. The inline reference constructors would add tables whose snapshot
// slots start with crc, which BFME does not have.

#include "GameLogic/Module/ObjectHelper.h"

#ifdef __OBJECT_DEFECTION_HELPER_H_
#error "bfme_object_helpers.h must come before ObjectDefectionHelper.h"
#endif
#define __OBJECT_DEFECTION_HELPER_H_

class ObjectDefectionHelperModuleData : public ModuleData
{

};

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
class ObjectDefectionHelper : public ObjectHelper
{

	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ObjectDefectionHelper, ObjectDefectionHelperModuleData )
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(ObjectDefectionHelper, "ObjectDefectionHelperPool" )	

private:

	UnsignedInt   m_defectionDetectionStart;				///< this is the timer, mentioned above (absolute frame, NOT counter)
	UnsignedInt   m_defectionDetectionEnd;					///< this is the timer, mentioned above (absolute frame, NOT counter)
	Real          m_defectionDetectionFlashPhase;   ///< keeps track of the flashing rate logarithmic curve
	Bool					m_doDefectorFX;	///<AmericaInfPilot uses defect to become temporarily "invulnerable"

public:

	ObjectDefectionHelper( Thing *thing, const ModuleData *modData );
	// virtual destructor prototype provided by memory pool object

	virtual UpdateSleepTime update();

	// Disabled conditions to process -- defection helper must ignore all disabled types.
	virtual DisabledMaskType getDisabledTypesToProcess() const { return DISABLEDMASK_ALL; }

	// specific to this class.
	void startDefectionTimer(UnsignedInt numFrames, Bool withDefectorFX = TRUE);

};

#ifdef __ObjectRepulsorHelper_H_
#error "bfme_object_helpers.h must come before ObjectRepulsorHelper.h"
#endif
#define __ObjectRepulsorHelper_H_

class ObjectRepulsorHelperModuleData : public ModuleData
{

};

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
class ObjectRepulsorHelper : public ObjectHelper
{

	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ObjectRepulsorHelper, ObjectRepulsorHelperModuleData )
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(ObjectRepulsorHelper, "ObjectRepulsorHelper" )	

public:

	ObjectRepulsorHelper( Thing *thing, const ModuleData *modData );
	// virtual destructor prototype provided by memory pool object

	virtual UpdateSleepTime update();

};

#ifdef __OBJECT_SMC_HELPER_H_
#error "bfme_object_helpers.h must come before ObjectSMCHelper.h"
#endif
#define __OBJECT_SMC_HELPER_H_

class ObjectSMCHelperModuleData : public ModuleData
{

};

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
class ObjectSMCHelper : public ObjectHelper
{

	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ObjectSMCHelper, ObjectSMCHelperModuleData )
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(ObjectSMCHelper, "ObjectSMCHelperPool" )	

public:

	ObjectSMCHelper( Thing *thing, const ModuleData *modData );
	// virtual destructor prototype provided by memory pool object

	virtual UpdateSleepTime update();

};

#ifdef __OBJECT_WEAPON_STATUS_HELPER_H_
#error "bfme_object_helpers.h must come before ObjectWeaponStatusHelper.h"
#endif
#define __OBJECT_WEAPON_STATUS_HELPER_H_

class ObjectWeaponStatusHelperModuleData : public ModuleData
{

};

// ------------------------------------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
class ObjectWeaponStatusHelper : public ObjectHelper
{

	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ObjectWeaponStatusHelper, ObjectWeaponStatusHelperModuleData )
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(ObjectWeaponStatusHelper, "ObjectWeaponStatusHelperPool" )	

protected:

	/*
		The ObjectWeaponStatusHelper needs to have its update run after all "normal"
		user update modules, so it redefines this. Please don't redefine this
		for other modules without very careful deliberation. (srj)
	*/
	virtual SleepyUpdatePhase getUpdatePhase() const
	{
		return PHASE_FINAL;
	}
public:

	ObjectWeaponStatusHelper( Thing *thing, const ModuleData *modData );
	// virtual destructor prototype provided by memory pool object

	virtual UpdateSleepTime update()
	{
		getObject()->adjustModelConditionForWeaponStatus();
		// unlike other helpers, this one must run every frame.
		return UPDATE_SLEEP_NONE; 
	}
};

#endif
