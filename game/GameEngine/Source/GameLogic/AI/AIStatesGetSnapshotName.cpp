// cl: /DNDEBUG /MD /EHsc
// Slot 2 of each class's Snapshot table: mov eax,<literal>; ret. The literal is
// the class name. Only the one virtual is declared: the decorated name needs
// nothing else. Evidence:
// targets/game/reverse/identity_evidence/getsnapshotname-slot2-family.md

class AIHarvestWorkSiteState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIHarvestWorkSiteState@@MAEPBDXZ, retail RVA 0x0015FE80, 6 bytes; table VA 0x010967E8.
const char *AIHarvestWorkSiteState::GetSnapshotName()
{
	return "AIHarvestWorkSiteState";
}

class AttackContesterStateMachine
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AttackContesterStateMachine@@MAEPBDXZ, retail RVA 0x0016AC50, 6 bytes; table VA 0x01097310.
const char *AttackContesterStateMachine::GetSnapshotName()
{
	return "AttackContesterStateMachine";
}

class AIAttackMeleeHordeWaitState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIAttackMeleeHordeWaitState@@MAEPBDXZ, retail RVA 0x00171110, 6 bytes; table VA 0x01097B68.
const char *AIAttackMeleeHordeWaitState::GetSnapshotName()
{
	return "AIAttackMeleeHordeWaitState";
}

class AIWaitUntilFinishedFiringState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIWaitUntilFinishedFiringState@@MAEPBDXZ, retail RVA 0x001712A0, 6 bytes; table VA 0x01097D40.
const char *AIWaitUntilFinishedFiringState::GetSnapshotName()
{
	return "AIWaitUntilFinishedFiringState";
}

class AIAttackFireWeaponState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIAttackFireWeaponState@@MAEPBDXZ, retail RVA 0x00171310, 6 bytes; table VA 0x01097DC0.
const char *AIAttackFireWeaponState::GetSnapshotName()
{
	return "AIAttackFireWeaponState";
}

class AIMeleeReAcquireState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIMeleeReAcquireState@@MAEPBDXZ, retail RVA 0x001715F0, 6 bytes; table VA 0x010980B0.
const char *AIMeleeReAcquireState::GetSnapshotName()
{
	return "AIMeleeReAcquireState";
}

class AIExitState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIExitState@@MAEPBDXZ, retail RVA 0x00171660, 6 bytes; table VA 0x01098120.
const char *AIExitState::GetSnapshotName()
{
	return "AIExitState";
}

class AIGuardState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIGuardState@@MAEPBDXZ, retail RVA 0x00171740, 6 bytes; table VA 0x010981E0.
const char *AIGuardState::GetSnapshotName()
{
	return "AIGuardState";
}

class AIHuntState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIHuntState@@MAEPBDXZ, retail RVA 0x00171890, 6 bytes; table VA 0x01098330.
const char *AIHuntState::GetSnapshotName()
{
	return "AIHuntState";
}

class AIMoveOntoWallState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIMoveOntoWallState@@MAEPBDXZ, retail RVA 0x00171DA0, 6 bytes; table VA 0x01098540.
const char *AIMoveOntoWallState::GetSnapshotName()
{
	return "AIMoveOntoWallState";
}

class AIIdleState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIIdleState@@MAEPBDXZ, retail RVA 0x00172140, 6 bytes; table VA 0x010985B0.
const char *AIIdleState::GetSnapshotName()
{
	return "AIIdleState";
}

class AIMoveToStateSA
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIMoveToStateSA@@MAEPBDXZ, retail RVA 0x00173670, 6 bytes; table VA 0x01098FA8.
const char *AIMoveToStateSA::GetSnapshotName()
{
	return "AIMoveToStateSA";
}

class AIUncontrollableCower
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIUncontrollableCower@@MAEPBDXZ, retail RVA 0x00174500, 6 bytes; table VA 0x010991D0.
const char *AIUncontrollableCower::GetSnapshotName()
{
	return "AIUncontrollableCower";
}

class AIFollowPathAsTeamState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIFollowPathAsTeamState@@MAEPBDXZ, retail RVA 0x001795E0, 6 bytes; table VA 0x01099C08.
const char *AIFollowPathAsTeamState::GetSnapshotName()
{
	return "AIFollowPathAsTeamState";
}

class AIAttackMeleeHordeApproachTargetState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIAttackMeleeHordeApproachTargetState@@MAEPBDXZ, retail RVA 0x0017F670, 6 bytes; table VA 0x0109A540.
const char *AIAttackMeleeHordeApproachTargetState::GetSnapshotName()
{
	return "AIAttackMeleeHordeApproachTargetState";
}

class AIAttackMeleeApproachState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIAttackMeleeApproachState@@MAEPBDXZ, retail RVA 0x0017F850, 6 bytes; table VA 0x0109A6C0.
const char *AIAttackMeleeApproachState::GetSnapshotName()
{
	return "AIAttackMeleeApproachState";
}

class AIFollowWaypointPathState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIFollowWaypointPathState@@MAEPBDXZ, retail RVA 0x0017F9F0, 6 bytes; table VA 0x0109A7B0.
const char *AIFollowWaypointPathState::GetSnapshotName()
{
	return "AIFollowWaypointPathState";
}

class AIFollowWaypointPathExactState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIFollowWaypointPathExactState@@MAEPBDXZ, retail RVA 0x0017FAF0, 6 bytes; table VA 0x0109A828.
const char *AIFollowWaypointPathExactState::GetSnapshotName()
{
	return "AIFollowWaypointPathExactState";
}

class AIWanderState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIWanderState@@MAEPBDXZ, retail RVA 0x0017FB70, 6 bytes; table VA 0x0109A8A8.
const char *AIWanderState::GetSnapshotName()
{
	return "AIWanderState";
}

class AIWanderInPlaceState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIWanderInPlaceState@@MAEPBDXZ, retail RVA 0x0017FBD0, 6 bytes; table VA 0x0109A910.
const char *AIWanderInPlaceState::GetSnapshotName()
{
	return "AIWanderInPlaceState";
}

class AIPanicState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIPanicState@@MAEPBDXZ, retail RVA 0x0017FC50, 6 bytes; table VA 0x0109A988.
const char *AIPanicState::GetSnapshotName()
{
	return "AIPanicState";
}

class AIMoveAwayAndCowerState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIMoveAwayAndCowerState@@MAEPBDXZ, retail RVA 0x001804A0, 6 bytes; table VA 0x0109AD88.
const char *AIMoveAwayAndCowerState::GetSnapshotName()
{
	return "AIMoveAwayAndCowerState";
}

class AIBackAwayState
{
protected:
	virtual const char *GetSnapshotName();
};

// ?GetSnapshotName@AIBackAwayState@@MAEPBDXZ, retail RVA 0x00180500, 6 bytes; table VA 0x0109AE00.
const char *AIBackAwayState::GetSnapshotName()
{
	return "AIBackAwayState";
}
